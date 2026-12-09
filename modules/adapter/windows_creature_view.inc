// 3.89.1: 4AECB0 owns the creature information window. Its parser, list
// grammar, height pass and draw pass work on the same native word records.
namespace windows_creature_view {
enum Hook:u32 { measure=0x18F00,paint,panel,preview,
    grammar_first=0x18F10,words_first=0x18F20,
    wearing_heading=windows_message_transfers::creature_heading_parser_first,
    carrying_heading=windows_message_transfers::creature_heading_parser_second };
enum class Input { bound,markup,control,heading,list_item };
struct WordCall {u32 site;Input input;};
constexpr WordCall words[]{
    {0xAED57,Input::bound},{0xAED63,Input::markup},
    {0xAF0EF,Input::bound},{0xAF0FD,Input::bound},{0xAF109,Input::markup},
    {0xAF165,Input::bound},{0xAF252,Input::bound},{0xAF25E,Input::control},
    {0xAF30C,Input::bound},{0xAF34B,Input::list_item},{0xAF39A,Input::markup},
    {0xAF415,Input::bound},{0xAF421,Input::control},{0xAF42F,Input::bound},
    {0xAF43B,Input::markup},{0xAF44B,Input::control},
    {0xAF47C,Input::control},{0xAF4AC,Input::control},
    {0xAF593,Input::list_item},{0xAF5E2,Input::markup},
    {0xAF685,Input::control},{0xAF6B5,Input::control},
    {0xAF7AB,Input::list_item},{0xAF80B,Input::markup},{0xAF824,Input::control},
    {0xAF8D4,Input::control},{0xAFA59,Input::bound},{0xAFB3A,Input::bound},
    {0xAFB75,Input::bound},{0xAFBED,Input::bound},{0xAFC19,Input::bound},
    {0xAFC4A,Input::bound},{0xAFCA4,Input::bound},{0xAFCDA,Input::bound},
    {0xAFDC9,Input::bound},{0xAFE18,Input::bound},{0xAFE57,Input::bound},
    {0xAFF32,Input::bound},{0xAFFB1,Input::bound},{0xB0004,Input::bound},
    {0xB002F,Input::bound},{0xB0073,Input::bound},{0xB00AE,Input::bound},
    {0xB012F,Input::control},{0xB016E,Input::bound},{0xB0199,Input::bound},
    {0xB031A,Input::bound},{0xB0361,Input::bound},{0xB039A,Input::bound},
    {0xB03C6,Input::bound},{0xB03F6,Input::bound},{0xB0426,Input::bound},
    {0xB0461,Input::bound},{0xB049F,Input::bound}
};
constexpr u32 grammar[]{0xAF38E,0xAF5D6,0xAF7FF};

// Addresses of native records ending in the localized list's separator.
// The next 561E90 consumes them synchronously before the paragraph is measured.
std::vector<char*> list_separators;

void append_hooks(std::vector<HookSpec>& hooks) {
    if(!windows_build::is_3891()) return;
    for(u32 i=0;i<std::size(words);++i)
        hooks.push_back(call(words_first+i,words[i].site,0x162300,0));
    // These two calls already have resident slots in the previous Adapter.
    hooks.push_back(call(wearing_heading,0xAF4A0,0x162300,0));
    hooks.push_back(call(carrying_heading,0xAF6A9,0x162300,0));
    for(u32 i=0;i<std::size(grammar);++i)
        hooks.push_back(call(grammar_first+i,grammar[i],0x161E90,0));
    hooks.push_back(call(measure,0xB04F6,0x10EB40,4));
    hooks.push_back(call(paint,0xB0586,0x10EB40,4));
    hooks.push_back(call(panel,0xB056C,0x116270,5));
    hooks.push_back(call(preview,0xB06A3,0x3CA90,0));
}

Status lend(const NativeEvent& e,u32& argument,const MessageText& source,Scope scope) {
    std::string text;
    auto status=message_project_source(source,true,text);
    if(status==Status::unavailable)
        status=decode_parser_original(ptr<const char>(argument),text);
    if(status!=Status::ok) return status;
    std::vector<char> encoded;
    status=encode_component_original(text.c_str(),encoded);
    return status==Status::ok ? lend_text(e,encoded,argument,scope) : status;
}

bool ideograph(u32 scalar) {
    return (scalar>=0x3400 && scalar<=0x9FFF) ||
        (scalar>=0xF900 && scalar<=0xFAFF) || (scalar>=0x20000 && scalar<=0x323AF);
}
bool closing_punctuation(u32 scalar) {
    switch(scalar) {
    case 0x2019:case 0x201D:case 0x3001:case 0x3002:case 0xFF01:case 0xFF09:
    case 0xFF0C:case 0xFF1A:case 0xFF1B:case 0xFF1F:return true;
    default:return false;
    }
}
std::string breakable_words(const std::vector<u32>& text) {
    // Supply word boundaries to 562300. Keep punctuation on the preceding
    // word and keep Latin names, including accented letters, together.
    std::string words;
    bool previous_ideograph=false;
    for(const auto scalar:text) {
        const bool current_ideograph=ideograph(scalar);
        if(!words.empty() && words.back()!=' ' && words.back()!='>' && words.back()!=',' &&
           scalar!=' ' && scalar!='<' && scalar!=',' && !closing_punctuation(scalar) &&
           (previous_ideograph || current_ideograph)) words+=' ';
        append_utf8(words,scalar);
        previous_ideograph=current_ideograph || closing_punctuation(scalar);
    }
    return words;
}

Status paragraph_space(const NativeEvent& e,DispatchResult& result) {
    const auto* word=ptr<const char>(e.frame->ebp-0x404);
    if(!contains_display(word)) return Status::ok;
    std::vector<char> utf8;
    const auto status=codec(layout_op::decode_native,word,utf8);
    if(status!=Status::ok) return status;
    std::vector<u32> scalars;
    if(!decode_utf8(utf8.data(),utf8.size()-1,scalars)) return Status::invalid;
    result.skip_original=std::any_of(scalars.begin(),scalars.end(),[](u32 scalar) {
        return ideograph(scalar) || closing_punctuation(scalar);
    });
    return Status::ok;
}

Status append(const NativeEvent& e,Input input) {
    const auto* original=ptr<const char>(e.frame->edx);
    // The wearing/carrying resource is uppercased in place. Its selected
    // expression was bound just before toupper changed those original bytes.
    const auto source=input==Input::heading ? windows_messages::values.at(e.frame->edx).text :
        input==Input::markup ? message_source_lookup("creature.profile.markup",original) :
        message_source_bound(original);
    std::string text;
    auto status=message_project_source(source,true,text);
    const bool translated=status==Status::ok;
    if(status==Status::unavailable) status=decode_parser_original(original,text);
    if(status!=Status::ok) return status;

    constexpr std::string_view comma="，";
    const bool separator=translated && input==Input::list_item && text.ends_with(comma);
    if(separator) text.resize(text.size()-comma.size());
    if(translated) {
        std::vector<u32> scalars;
        if(!decode_utf8(text.data(),text.size(),scalars)) return Status::invalid;
        text=breakable_words(scalars);
        // 561E90 counts a comma only at the end of a word. Keep this
        // separator on the actual last word, including after a CJK glyph.
        if(separator) text.push_back(',');
    }
    std::vector<char> encoded;
    status=encode_component_original(text.c_str(),encoded);
    if(status!=Status::ok) return status;
    if(translated) {
        status=paragraph_capacity(encoded.data());
        if(status!=Status::ok) return status;
    }
    return lend_text(e,encoded,e.frame->edx,separator ? Scope::creature_list_item : Scope::allocation);
}

Status finish_list() {
    const auto separators=std::move(list_separators);
    list_separators.clear();
    if(separators.empty()) return Status::ok;
    std::vector<char> comma,conjunction;
    auto status=encode_component_original("，",comma);
    if(status==Status::ok) status=encode_component_original("和",conjunction);
    if(status!=Status::ok) return status;
    for(auto* record:separators) {
        const std::string_view word(record);
        // 561E90 has already chosen the last and penultimate separators.
        // A removed comma stays removed. Untranslated words and commas that
        // came from names are outside this set of native record addresses.
        if(word.ends_with(',')) std::memcpy(record+word.size()-1,comma.data(),comma.size());
        else if(word.ends_with(" and"))
            std::memcpy(record+word.size()-4,conjunction.data(),conjunction.size());
    }
    return Status::ok;
}

Status preview_text(const NativeEvent& e) {
    if(!chinese_enabled) return Status::ok;
    if(e.id==we_preview_summary)
        return lend(e,e.arguments[0],message_source_lookup("creature.profile.ui",
            ptr<const char>(e.arguments[0])),Scope::text);

    const bool button=e.id==we_preview_button;
    auto& argument=e.arguments[button ? 1 : 0];
    const auto* original=ptr<const char>(argument);
    const auto* suffix=button ? std::strchr(original,'.')+1 : original;
    std::string key;
    if(button) key="ui.launch_encyclopedia";
    else if(const auto* topic=windows_find_topic(original))
        key=std::string("topic.")+topic->key+".title";
    const auto native=message_source_utf8(suffix);
    std::vector<char> encoded;
    auto status=key.empty() ? Status::unavailable :
        resolve_display_text(TextComponent::culture_text,native.c_str(),key.c_str(),encoded);
    if(status==Status::unavailable) status=encode_component_original(native.c_str(),encoded);
    if(status!=Status::ok) return status;
    if(button) encoded.insert(encoded.begin(),original,suffix);
    return lend_text(e,encoded,argument,button ? Scope::setup_exit : Scope::text,
        button ? *at<u32>(0x5F54A9C) : e.arguments[2]);
}

Status dispatch(const NativeEvent& e,DispatchResult&,bool& handled) {
    const bool word=e.id>=words_first && e.id<words_first+std::size(words);
    const bool heading=e.id==wearing_heading || e.id==carrying_heading;
    const bool join=e.id>=grammar_first && e.id<grammar_first+std::size(grammar);
    handled=windows_build::is_3891() && (word || heading || join ||
        e.id==measure || e.id==paint || e.id==panel || e.id==preview);
    if(!handled) return Status::ok;
    if(word || heading || join) {
        if(e.phase==NativePhase::after) {
            native_component_binding::end_native_parser_without_recording();
            if(join) return finish_list();
            if(in(Scope::creature_list_item)) {
                // 562300 leaves the counter on the next record for nonempty
                // input ending in a comma, after advancing past that word.
                const auto index=*at<u32>(0xA225314)-1;
                list_separators.push_back(at<char>(0xA225318)+index*0x82);
            }
            return Status::ok;
        }
        native_component_binding::begin_native_parser_without_recording();
        if(join || !chinese_enabled) return Status::ok;
        const auto input=heading ? Input::heading : words[e.id-words_first].input;
        return input==Input::control ? Status::ok : append(e,input);
    }
    if(e.phase==NativePhase::after) {
        native_component_binding::end_native_owner();
        return Status::ok;
    }
    native_component_binding::begin_native_owner();
    if(!chinese_enabled) return Status::ok;
    if(e.id==preview) begin(e,Scope::creature_preview);
    else if(e.id==panel)
        return lend(e,e.arguments[2],message_source_lookup("npc",
            ptr<const char>(e.arguments[2])),Scope::titled_panel);
    else {
        begin(e,Scope::creature_paragraph);
        begin(e,Scope::paragraph,e.arguments[3]);
    }
    return Status::ok;
}
}
