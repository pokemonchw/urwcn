// Windows 3.89.1 FC6E0 / FC8D0 own the armour coverage page.
// Only synchronous native text inputs are borrowed; no page, positions,
// pixels or redraw records are retained. See 20261204-armour-coverage-native.md.
namespace windows_armour {
enum Hook:u32 { frame=0x18E00,header,against,preview,header_fit,header_index,
    text_first=0x18E10,button_first=0x18E20 };
constexpr u32 text_calls[]{0xFC799,0xFC7E1,0xFC817,0xFC84B,0xFC8A5};
constexpr u32 button_calls[]{0xFCA39,0xFCA4D,0xFCA61,0xFCA75,
    0xFCA89,0xFCAA0,0xFCAB7,0xFCACE};
// FCB7A/FCB7C compare 26 original font8 cells; FCB81 writes '..' at byte 24.
// This input exists only from those native index instructions to FCBC3, with
// no input wait in between. It is never a UI resource, cache or handoff field.
std::vector<char> item_header_input;

// Translate the actual original input, including the native highlight/dot
// grammar for action labels. Missing translations use that same input under
// the user's explicit original-text display authorization.
Status resolve(const char* original,const char* domain,std::vector<char>& encoded) {
    const auto native=message_source_utf8(original);
    auto status=resolve_display_text(TextComponent::message_value,native.c_str(),domain,encoded);
    if(status==Status::unavailable) status=encode_component_original(native.c_str(),encoded);
    return status;
}
Status lend(const NativeEvent& e,u32& destination,Scope scope,const char* domain="armour.ui") {
    std::vector<char> encoded;
    const auto status=resolve(ptr<char>(destination),domain,encoded);
    return status==Status::ok ? lend_text(e,encoded,destination,scope,
        scope==Scope::setup_exit ? *at<u32>(0x5F54A9C) : 0) : status;
}
Status heading(const NativeEvent& e) {
    return lend(e,e.frame->ecx,Scope::titled_panel);
}
Status preview_text(const NativeEvent& e) {
    if(e.id==we_preview_title)
        return lend(e,e.arguments[0],Scope::text);
    if(e.id==we_preview_summary)
        return lend(e,e.arguments[0],Scope::text,"encyclopedia.preview.input");
    // F1's native keycap, English lookup topic and original action stay intact.
    const auto* original=ptr<char>(e.arguments[1]);
    const auto* suffix=std::strchr(original,'.')+1;
    std::vector<char> encoded;
    const auto native=message_source_utf8(suffix);
    auto status=resolve_display_text(TextComponent::culture_text,native.c_str(),"ui.launch_encyclopedia",encoded);
    if(status==Status::unavailable) status=encode_component_original(native.c_str(),encoded);
    if(status!=Status::ok) return status;
    encoded.insert(encoded.begin(),original,suffix);
    return lend_text(e,encoded,e.arguments[1],Scope::setup_exit,*at<u32>(0x5F54A9C));
}
Status header_text(const NativeEvent& e) {
    // FCB30..FCBA7 selects overall, selected, or the uppercase copy of the
    // actual filter string. Only the third branch carries an item name;
    // resolve its original input rather than the bytewise uppercase copy.
    const auto mode=*ptr<u32>(e.frame->ebp-0x78);
    const auto filter=*ptr<u32>(e.frame->ebp-0x7C);
    if(!mode || !filter) return lend(e,e.arguments[2],Scope::titled_panel);
    auto encoded=std::move(item_header_input);item_header_input.clear();
    auto status=Status::ok;
    if(encoded.empty())
        status=encode_component_original(message_source_utf8(ptr<char>(e.arguments[2])).c_str(),encoded);
    return status==Status::ok ? lend_text(e,encoded,e.arguments[2],Scope::titled_panel) : status;
}
Status fit_header(const NativeEvent& e,DispatchResult& result) {
    item_header_input.clear();
    // Only CF is live at the following native JB. Preserve SUB ECX,EDX and
    // provide that same branch's comparison, without relocating a short jump.
    e.frame->ecx-=e.frame->edx;
    e.frame->eflags=(e.frame->eflags&~1u)|(e.frame->ecx<26 ? 1u : 0u);
    result.skip_original=1;
    if(!chinese_enabled) return Status::ok;
    MessageText source;
    const auto* filter=ptr<char>(*ptr<u32>(e.frame->ebp-0x7C));
    if(!windows_combat_declarations::lexical(message_source_utf8(filter),'i',source))
        return Status::ok; // This actual name cannot be translated; native input continues.
    std::string translated;
    auto status=message_project_source(source,true,translated);
    if(status==Status::unavailable) return Status::ok;
    if(status!=Status::ok) return status;
    status=codec(layout_op::encode_native,translated.c_str(),item_header_input);
    if(status!=Status::ok) return status;
    render::Metrics measured{};
    status=metrics_at_outline(item_header_input.data(),1,measured);
    if(status!=Status::ok) return status;
    e.frame->eflags=(e.frame->eflags&~1u)|(measured.logical_width<26*8 ? 1u : 0u);
    return Status::ok;
}
Status index_header(DispatchResult& result) {
    if(item_header_input.empty()) return Status::ok;
    const std::string input(item_header_input.data());
    std::size_t retained{};
    for(std::size_t next=0;next<input.size();) {
        next+=native_button::character_bytes(input.c_str()+next);
        const auto prefix=input.substr(0,next);
        render::Metrics measured{};
        const auto status=metrics_at_outline(prefix.c_str(),1,measured);
        if(status!=Status::ok) return status;
        if(measured.logical_width>24*8) break;
        retained=next;
    }
    // Extend only FCB81/FCB87's original two-dot and NUL stores to a complete
    // encoded-glyph boundary. The native branch owns when truncation occurs.
    item_header_input.resize(retained+3);
    item_header_input[retained]='.';item_header_input[retained+1]='.';
    item_header_input[retained+2]='\0';
    result.resume_rva=0xFCB8A;
    return Status::ok;
}
void append_hooks(std::vector<HookSpec>& hooks) {
    if(!windows_build::is_3891()) return;
    // Shared FC676 heading and 43CA90 preview leaves reuse their existing
    // hooks through synchronous scopes, without installing duplicate patches.
    hooks.push_back(call(frame,0xFC732,0xFC650,0));
    hooks.push_back(call(header,0xFCBC3,0x115E70,4));
    hooks.push_back(call(against,0xFCD4C,0x10E5A0,3));
    hooks.push_back(call(preview,0xFCAE0,0x3CA90,0));
    hooks.push_back(inline_hook(header_fit,0xFCB7A,{0x2B,0xCA,0x83,0xF9,0x1A}));
    hooks.push_back(inline_hook(header_index,0xFCB81,{0x66,0xC7,0x45,0xA8,0x2E,0x2E,0x88,0x45,0xAA}));
    for(u32 i=0;i<std::size(text_calls);++i)
        hooks.push_back(call(text_first+i,text_calls[i],0x10E5A0,3));
    for(u32 i=0;i<std::size(button_calls);++i)
        hooks.push_back(call(button_first+i,button_calls[i],0xCFAF0,2));
}
Status dispatch(const NativeEvent& e,DispatchResult& result,bool& handled) {
    const bool text=e.id>=text_first && e.id<text_first+std::size(text_calls);
    const bool button=e.id>=button_first && e.id<button_first+std::size(button_calls);
    handled=(e.id>=frame && e.id<=header_index) || text || button;
    if(!handled) return Status::ok;
    const bool native_owner=e.id==frame || e.id==header || e.id==preview || button;
    if(e.phase==NativePhase::after) {
        if(native_owner) native_component_binding::end_native_owner();
        return Status::ok;
    }
    if(e.id==header_fit) return fit_header(e,result);
    if(e.id==header_index) return index_header(result);
    if(native_owner) native_component_binding::begin_native_owner();
    if(e.id==frame) {begin(e,Scope::armour_frame);return Status::ok;}
    if(e.id==preview) {begin(e,Scope::armour_preview);return Status::ok;}
    if(e.id==header) return header_text(e);
    if(button) {
        begin(e,Scope::armour_button);
        return lend(e,e.arguments[1],Scope::setup_exit);
    }
    return lend(e,e.arguments[0],Scope::text);
}
}
