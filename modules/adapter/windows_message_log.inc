// Windows 3.89.1 FE2B0 reads msglog.txt and owns its 70 native records,
// pagination, paragraphs, Menu and note editor. No translated rows are saved.
namespace windows_message_log {
enum Hook:u32 { panel=0x18B00,counter_format,exit_button,note_button,note_prompt,debug_metadata,
    previous_page,next_page,read_page,open_note,close_log,
    body=native_generic_menu_language::history_append,
    paragraph=native_generic_menu_language::history_paragraph,
    record_width=native_generic_menu_language::history_line_width,
    counter_draw=native_generic_menu_language::history_footer };

constexpr u32 record_count=70,record_bytes=0x400;
bool waiting{};

const char* record(u32 index) {
    return at<const char>(0x61A9DB0)+index*record_bytes;
}

void begin_wait(const NativeEvent& event) {
    if(!chinese_enabled) return;
    std::vector<std::string> records;
    const auto last=*ptr<const u32>(event.frame->esp+0x18);
    const auto* numbers=at<const u32>(0x61A9AA0);
    // FE66A receives the native end of the page. Queue the newest retained
    // records first, then the preceding native ring records.
    for(u32 offset=0;offset<record_count;++offset) {
        const auto index=(last+record_count-offset)%record_count;
        if(numbers[index]) records.push_back(message_source_utf8(record(index)));
    }
    windows_message_log_translation::service->submit(records);
    waiting=true;
}

bool ready() {
    return waiting && chinese_enabled && windows_message_log_translation::service->ready();
}

std::string displayed(const char* native) {
    auto original=message_source_utf8(native);
    return chinese_enabled ? windows_message_log_translation::service->display(std::move(original)) : original;
}

void append_hooks(std::vector<HookSpec>& hooks) {
    if(!windows_build::is_3891()) return;
    hooks.push_back(call(panel,0xFE478,0x116270,5));
    // The four history hooks already installed by generic_menu retain their
    // IDs and sites. Their complete text handling is dispatched below.
    hooks.push_back(call(counter_format,0xFEA0B,0x10D0,5));
    hooks.push_back(call(exit_button,0xFEB38,0xCFAF0,2));
    hooks.push_back(call(note_button,0xFEB66,0xCFAF0,2));
    hooks.push_back(call(note_prompt,0xFEC95,0x10E5A0,3));
    hooks.push_back(call(debug_metadata,0xFE957,0x162300,0));
    hooks.push_back(call(previous_page,0xFEAF1,0xCFAF0,2));
    hooks.push_back(call(next_page,0xFEB0A,0xCFAF0,2));
    auto read=inline_hook(read_page,0xFE320,{0x68,0,0,0,0});
    const auto directory=address(at<void>(0xA383C90));
    std::memcpy(read.expected+1,&directory,4);hooks.push_back(read);
    auto edit=inline_hook(open_note,0xFEBCB,{0xA1,0,0,0,0});
    const auto surface=address(at<void>(0x61BBB10));
    std::memcpy(edit.expected+1,&surface,4);hooks.push_back(edit);
    hooks.push_back(call(close_log,0xFEDDA,0x10D420,0));
}

native_text_resource::TextSource source(const char* original,const char* domain) {
    return native_text_resource::from_request({TextComponent::message_value,original,domain});
}
Status display(const NativeEvent& e,u32& destination,Scope scope) {
    const auto* original=ptr<const char>(destination);
    const bool button=e.id==exit_button || e.id==note_button;
    // CFAF0 keeps its original key token and action. Only the suffix is text.
    const auto* suffix=button ? std::strchr(original,'.')+1 : original;
    auto text=source(suffix,"message.log.ui");
    if(button) text.prefix.assign(original,suffix);
    std::vector<char> encoded;
    if(chinese_enabled) {
        auto status=native_text_resource::resolve_source(text,resolve_display_text,
            encode_component_original,encoded);
        if(status==Status::unavailable) {
            // Keep the complete native input, including a button's key prefix.
            std::string native;
            status=decode_parser_original(original,native);
            if(status==Status::ok) status=encode_component_original(native.c_str(),encoded);
            if(status==Status::ok) text=native_text_resource::original_text(native.c_str());
        }
        if(status!=Status::ok) return status;
    }
    native_component_binding::bind_source(e,text);
    if(button) native_menu_component::bind_constructor_row(e.token,text);
    return chinese_enabled ? lend_text(e,encoded,destination,scope) : Status::ok;
}
Status dispatch(const NativeEvent& e,DispatchResult& result,bool& handled) {
    handled=windows_build::is_3891() && ((e.id>=panel && e.id<=close_log) ||
        e.id==body || e.id==paragraph || e.id==record_width || e.id==counter_draw);
    if(!handled) return Status::ok;
    if(e.id==read_page) {
        waiting=false;
        if(chinese_enabled) windows_message_log_translation::service->begin_page();
        return Status::ok;
    }
    if(e.id==open_note || e.id==close_log) {
        waiting=false;
        return Status::ok;
    }
    if(e.id==record_width) {
        if(e.phase==NativePhase::after) return Status::ok;
        // FE5C0 copies this exact English input into the native ring record.
        // Extend the same width operand before the game's 780-pixel compare;
        // its one/two-line flag and page selection remain native decisions.
        const auto* original=ptr<const char>(e.frame->esp+0x950);
        const native_name_input::UnicodeMeasure unicode(original);
        std::vector<char> encoded;
        auto status=encode_component_original(displayed(original).c_str(),encoded);
        if(status!=Status::ok) return status;
        render::Metrics measured{};status=metrics_at_outline(encoded.data(),0,measured);
        if(status!=Status::ok) return status;
        e.frame->ecx-=e.frame->edx;
        e.frame->eax=static_cast<u32>(measured.logical_width);
        result.skip_original=1;
        return Status::ok;
    }
    if(e.id==body || e.id==debug_metadata) {
        if(e.phase==NativePhase::after) {
            native_component_binding::end_native_parser_without_recording();
            return Status::ok;
        }
        if(e.id==body) native_component_binding::clear_paragraph_builder();
        native_component_binding::begin_native_parser_without_recording();
        if(e.id==debug_metadata) {
            const auto* original=ptr<const char>(e.frame->edx);
            native_component_binding::bind_source(e,windows_inventory::expression(
                original,windows_messages::values.at(e.frame->edx).text));
            return Status::ok;
        }
        const auto text=displayed(ptr<const char>(e.frame->edx));
        native_component_binding::bind_source(e,native_text_resource::original_text(text.c_str()));
        return Status::ok;
    }
    if(e.id==counter_format) {
        if(e.phase==NativePhase::after) return Status::ok;
        return display(e,e.arguments[1],Scope::allocation);
    }
    if(e.phase==NativePhase::after) {
        native_component_binding::end_native_owner();
        return Status::ok;
    }
    // These actual component calls paint immediately into the native target.
    // Do not register their positions as another set of redraw components.
    native_component_binding::begin_native_owner();
    if(e.id==paragraph) {
        if(!chinese_enabled) {
            // FE710/FE724 select (first record + row) modulo 70. At FE9BB,
            // eight arguments and the CALL return address precede those locals.
            const auto first=*ptr<const u32>(e.frame->esp+0x48);
            const auto row=*ptr<const u32>(e.frame->esp+0x64);
            if(native_name_input::contains_utf8(record((first+row)%record_count)))
                begin(e,Scope::profile_identity_unicode);
        }
        begin(e,Scope::paragraph,e.arguments[3]);return Status::ok;
    }
    if(e.id==counter_draw) {begin(e,Scope::text,e.arguments[2]);return Status::ok;}
    auto& destination=e.arguments[e.id==panel ? 2 :
        e.id==exit_button || e.id==note_button || e.id==previous_page || e.id==next_page ? 1 : 0];
    return display(e,destination,e.id==panel ? Scope::titled_panel :
        e.id==note_prompt ? Scope::text : Scope::setup_exit);
}
}
