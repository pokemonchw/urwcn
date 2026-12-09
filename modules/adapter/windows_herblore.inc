// 3.89.1: 43A6E0 builds the information popup from the selected item,
// the known effects and the native recognition result.
namespace windows_herblore {
enum Hook:u32 { measure=0x19000,paint,panel,debug_format,
    grammar_first=0x19010,words_first=0x19020,
    body=native_parent_cache_language::herb_paragraph_body,
    finished=native_parent_cache_language::herb_paragraph_finished };
enum class Input { ui,name,effect };
struct WordCall { u32 site; Input input; };
constexpr WordCall words[]{
    {0x3A723,Input::name},{0x3A72F,Input::ui},{0x3A774,Input::ui},
    {0x3A789,Input::ui},{0x3A7CD,Input::effect},{0x3A7FA,Input::ui},
    {0x3A80F,Input::ui},{0x3A84D,Input::effect},{0x3A87A,Input::ui},
    {0x3A88F,Input::ui},{0x3A8CD,Input::effect},{0x3A8FA,Input::ui},
    {0x3A90F,Input::ui},{0x3A94D,Input::effect},{0x3A97A,Input::ui},
    {0x3A98F,Input::ui},{0x3A9CD,Input::effect},{0x3A9FA,Input::ui},
    {0x3AA6D,Input::ui}
};
constexpr u32 grammar[]{0x3A7EE,0x3A86E,0x3A8EE,0x3A96E,0x3A9EE};
// Only the current list's terminal word records, until its native join call.
std::vector<char*> list_separators;

void append_hooks(std::vector<HookSpec>& hooks) {
    if(!windows_build::is_3891()) return;
    hooks.push_back(inline_hook(body,0x3A71B,{0x8D,0x95,0xF8,0xF7,0xFF,0xFF}));
    hooks.push_back(inline_hook(finished,0x3AB2B,{0x6A,1,0x56,0x68,0x2C,1,0,0}));
    for(u32 i=0;i<std::size(words);++i)
        hooks.push_back(call(words_first+i,words[i].site,0x162300,0));
    for(u32 i=0;i<std::size(grammar);++i)
        hooks.push_back(call(grammar_first+i,grammar[i],0x161E90,0));
    hooks.push_back(call(debug_format,0x3AA24,0x10D0,4));
    hooks.push_back(call(measure,0x3AACA,0x10EB40,4));
    hooks.push_back(call(panel,0x3AB0C,0x116270,5));
    hooks.push_back(call(paint,0x3AB26,0x10EB40,4));
}

Status lend(const NativeEvent& event,u32& argument,const MessageText& source,bool effect=false) {
    std::string text;
    auto status=message_project_source(source,true,text);
    const bool translated=status==Status::ok;
    if(status==Status::unavailable) status=decode_parser_original(ptr<const char>(argument),text);
    if(status!=Status::ok) return status;
    const bool words_input=event.id!=panel;
    if(words_input && translated) {
        std::vector<u32> scalars;
        if(!decode_utf8(text.data(),text.size(),scalars)) return Status::invalid;
        text=native_cjk_words::breakable_words(scalars);
        // 561E90 handles commas after each effect. Keep the last comma in
        // that native grammar until the game has picked the list separators.
        if(effect) text.push_back(',');
    }
    std::vector<char> encoded;
    status=encode_component_original(text.c_str(),encoded);
    if(status!=Status::ok) return status;
    if(words_input) {
        status=paragraph_capacity(encoded.data());
        if(status!=Status::ok) return status;
    }
    const auto scope=!words_input ? Scope::titled_panel :
        translated && effect ? Scope::herblore_effect : Scope::allocation;
    return lend_text(event,encoded,argument,scope);
}

Status append(const NativeEvent& event,Input input) {
    auto& argument=event.frame->edx;
    const auto* original=ptr<const char>(argument);
    switch(input) {
    case Input::name:
        // 43A6F5..43A70F copies 451770's return into EBP-808h using ESI
        // as the destination-source delta. 5620C0 preserves that register.
        return lend(event,argument,message_source_bound(ptr<const char>(argument-event.frame->esi)));
    case Input::effect: {
        // Each original 4010D0 call delivers the actual effect plus the
        // comma from "%s,". Look up the exact clause in the existing catalog.
        auto text=message_source_utf8(original);
        text.pop_back();
        return lend(event,argument,native_message_source::lookup(
            TextComponent::message_value,std::move(text),"herbal.effect.text"),true);
    }
    case Input::ui:
        return lend(event,argument,message_source_lookup("herblore.ui",original));
    }
    return Status::ok;
}

Status dispatch(const NativeEvent& event,DispatchResult&,bool& handled) {
    const auto id=event.id;
    const bool word=id>=words_first && id<words_first+std::size(words);
    const bool join=id>=grammar_first && id<grammar_first+std::size(grammar);
    handled=windows_build::is_3891() && (word || join || id==body || id==finished ||
        id==measure || id==paint || id==panel || id==debug_format);
    if(!handled) return Status::ok;
    if(id==body) {
        native_component_binding::begin_native_parser_without_recording();
        native_component_binding::begin_native_owner();
        return Status::ok;
    }
    if(id==finished) {
        native_component_binding::end_native_owner();
        native_component_binding::end_native_parser_without_recording();
        return Status::ok;
    }
    if(event.phase==NativePhase::after) {
        if(join) return native_cjk_words::finish_list(list_separators,"并");
        if(word && in(Scope::herblore_effect))
            list_separators.push_back(native_cjk_words::last_word());
        return Status::ok;
    }
    if(!chinese_enabled || join) return Status::ok;
    if(word) return append(event,words[id-words_first].input);
    if(id==measure || id==paint) {
        begin(event,Scope::cjk_paragraph);
        begin(event,Scope::paragraph,event.arguments[3]);
        return Status::ok;
    }
    auto& argument=event.arguments[id==panel ? 2 : 1];
    return lend(event,argument,message_source_lookup("herblore.ui",ptr<const char>(argument)));
}
}
