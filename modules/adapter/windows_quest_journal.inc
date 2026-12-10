// Windows 3.89.1: 557D10 builds the shared summary/detail header.
// 557AF0 draws its NPC and location block into the same native target.
namespace windows_quest_journal {
enum Hook:u32 { region_copy=0x19100,format_first=0x19110,text_first=0x19120 };
enum Format:u32 { days_ago,assigned,assigned_debug,completed,completed_debug,npc_debug };
enum Text:u32 { active_title,completed_title,quest_status,npc,npc_id,place,region };
struct FormatCall {u32 site,words;};
constexpr FormatCall formats[]{
    {0x157FB0,3},{0x157FD5,4},{0x157FFE,4},{0x158022,3},{0x158057,6},{0x157BFA,3}
};
constexpr u32 texts[]{0x157E81,0x157F2F,0x15809E,0x157BD4,0x157C20,0x157C77,0x157CED};

void append_hooks(std::vector<HookSpec>& hooks) {
    if(!windows_build::is_3891()) return;
    hooks.push_back(inline_hook(region_copy,0x157C8E,{0x8D,0x95,0xF4,0xFB,0xFF,0xFF}));
    for(u32 i=0;i<std::size(formats);++i)
        hooks.push_back(call(format_first+i,formats[i].site,0x10D0,formats[i].words));
    for(u32 i=0;i<std::size(texts);++i)
        hooks.push_back(call(text_first+i,texts[i],0x10E260,4));
}

void bind_format(const NativeEvent& e,Format kind) {
    using windows_message_calendar::number;
    const auto* pattern=ptr<const char>(e.arguments[1]);
    auto resource=message_source_lookup(kind==days_ago ? "hud.map" : "quest.journal",pattern);
    std::vector<MessageText> values;
    std::vector<std::string> conversions;
    if(kind==assigned || kind==completed) {
        values.push_back(windows_hud_map_text::age(ptr<const char>(e.arguments[2])));
        conversions.emplace_back("%s");
        if(kind==assigned) {
            values.push_back(number(e.arguments[3]));
            conversions.emplace_back("%d");
        }
    } else {
        for(u32 i=2;i<e.argument_count;++i) {
            values.push_back(number(e.arguments[i]));
            conversions.emplace_back("%d");
        }
    }
    message_bind_source(ptr<const char>(e.arguments[0]),
        native_message_source::format(std::move(resource),std::move(values),std::move(conversions)));
}

Status draw_text(const NativeEvent& e,Text kind) {
    const auto* original=ptr<const char>(e.arguments[1]);
    MessageText source;
    if(kind==active_title || kind==completed_title) {
        // The header displays 4D3DB0's uppercased copy. Resolve the same
        // by-value quest record from which the game obtained that title.
        const auto status=windows_message_quest_records::title_source(
            ptr<const char>(e.frame->ebp-0xFDEC),source);
        if(status==Status::unavailable) return Status::ok;
        if(status!=Status::ok) return status;
    } else if(kind==region) {
        // 557CBE capitalizes the first byte after the native region copy.
        auto binding=windows_messages::values.extract(address(original));
        source=std::move(binding.mapped().text);
    } else {
        source=message_source_bound(original);
        if(kind==quest_status || kind==npc_id)
            windows_messages::values.erase(address(original));
        // A completed task formats both statuses from the same age buffer.
        // Release its source after the game has chosen the final status.
        if(kind==quest_status)
            windows_messages::values.erase(e.frame->ebp-0x40C);
    }
    std::string utf8;
    auto status=message_project_source(source,true,utf8);
    if(status==Status::unavailable) return Status::ok;
    if(status!=Status::ok) return status;
    std::vector<char> encoded;
    status=encode_component_original(utf8.c_str(),encoded);
    if(status!=Status::ok) return status;
    return lend_text(e,encoded,e.arguments[1],Scope::hud_renderer_text,e.arguments[3]&1u);
}

Status dispatch(const NativeEvent& e,DispatchResult&,bool& handled) {
    const bool format=e.id>=format_first && e.id<format_first+std::size(formats);
    const bool text=e.id>=text_first && e.id<text_first+std::size(texts);
    handled=format || text || e.id==region_copy;
    if(!handled || !chinese_enabled) return Status::ok;
    if(format && e.phase==NativePhase::after)
        bind_format(e,static_cast<Format>(e.id-format_first));
    if(text && e.phase==NativePhase::before)
        return draw_text(e,static_cast<Text>(e.id-text_first));
    if(e.id==region_copy) {
        const auto* original=ptr<const char>(e.frame->eax);
        message_bind_copy(ptr<char>(e.frame->ebp-0x40C),original,message_source_bound(original));
    }
    return Status::ok;
}
}
