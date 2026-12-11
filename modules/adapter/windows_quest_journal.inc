// Windows 3.89.1: 557D10 builds the shared summary/detail header and detail
// paragraphs. 558CE0 constructs the list, its help and navigation controls.
namespace windows_quest_journal {
enum Hook:u32 { region_copy=0x19100,format_first=0x19110,text_first=0x19120,
    body=0x19130,linked_body,list_help,button_first=0x19140 };
enum Format:u32 { days_ago,assigned,assigned_debug,completed,completed_debug,npc_debug };
enum Text:u32 { active_title,completed_title,quest_status,npc,npc_id,place,region };
struct FormatCall {u32 site,words;};
constexpr FormatCall formats[]{
    {0x157FB0,3},{0x157FD5,4},{0x157FFE,4},{0x158022,3},{0x158057,6},{0x157BFA,3}
};
constexpr u32 texts[]{0x157E81,0x157F2F,0x15809E,0x157BD4,0x157C20,0x157C77,0x157CED};
constexpr u32 buttons[]{0x1586A6,0x1586C8,0x15903A,0x159063,0x159090};

void append_hooks(std::vector<HookSpec>& hooks) {
    if(!windows_build::is_3891()) return;
    hooks.push_back(inline_hook(region_copy,0x157C8E,{0x8D,0x95,0xF4,0xFB,0xFF,0xFF}));
    for(u32 i=0;i<std::size(formats);++i)
        hooks.push_back(call(format_first+i,formats[i].site,0x10D0,formats[i].words));
    for(u32 i=0;i<std::size(texts);++i)
        hooks.push_back(call(text_first+i,texts[i],0x10E260,4));
    hooks.push_back(call(body,0x15825B,0x162300,0));
    hooks.push_back(call(linked_body,0x1584C7,0x162300,0));
    hooks.push_back(call(list_help,0x158E0D,0x162530,0));
    for(u32 i=0;i<std::size(buttons);++i)
        hooks.push_back(call(button_first+i,buttons[i],0xCFD10,3));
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

Status lend_words(const NativeEvent& e,std::vector<char>& encoded) {
    const auto status=encode_component_words(encoded);
    if(status!=Status::ok) return status;
    return lend_text(e,encoded,e.frame->edx,Scope::allocation);
}

Status help_record(const NativeEvent& e) {
    const auto* original=ptr<const char>(e.frame->edx);
    std::vector<char> encoded;
    const auto status=translate(TextComponent::message_value,original,"quest.journal",encoded);
    if(status==Status::unavailable) return Status::ok;
    return status==Status::ok ? lend_words(e,encoded) : status;
}

bool equipment_quantity(const std::string& input,char,MessageText& source) {
    using namespace native_message_source;
    using windows_conversation_sources::Rule;
    using windows_conversation_sources::match;
    // 549E20/549E44 save either a numbered stack or one named item.
    // The stored item spelling can include a name entered by the player.
    static const Rule quantities[]{
        {"one {0}","i",'t',"0","conversation.form.t.i",{"one ",""},{0}},
        {"{0} of those {1}","vi",'t',"10","conversation.form.t.vi",{""," of those ",""},{0,1}}
    };
    const auto operand=[](const std::string& value,char kind,MessageText& text) {
        if(kind=='v') return windows_conversation_sources::domain(value,kind,text);
        if(!windows_conversation_sources::parse_impl(value,kind,text,true) ||
           text.kind==Kind::unavailable) text=original(value);
        return true;
    };
    for(const auto& quantity:quantities) {
        std::vector<std::string> operands(quantity.slots.size());
        std::vector<MessageText> values;
        if(!match(quantity,input,0,0,operands,values,operand)) continue;
        if(values.size()==2) {
            std::swap(values[0],values[1]);
            source=format(message_source_lookup(quantity.domain.c_str(),quantity.source.c_str()),
                std::move(values),{"{1}","{0}"});
        } else {
            source=format(message_source_lookup(quantity.domain.c_str(),quantity.source.c_str()),
                std::move(values),{"{0}"});
        }
        return true;
    }
    return false;
}

bool equipment_source(const std::string& input,MessageText& source) {
    using namespace native_message_source;
    using windows_conversation_sources::Rule;
    using windows_conversation_sources::match;
    // 54A117/54A132 append a request to one of two exact categories.
    static const Rule introduction{
        "It appears you've got {0} and that's just what I happen to need. Say, would it be possible for you to give me {1}, huh?",
        "tq",'t',"01","",
        {"It appears you've got "," and that's just what I happen to need. Say, would it be possible for you to give me ",", huh?"},{0,1}};
    const auto intro_operand=[](const std::string& value,char kind,MessageText& text) {
        if(kind=='q') return equipment_quantity(value,kind,text);
        if(value!="nice knives" && value!="quality arrows") return false;
        text=message_source_lookup("quest.need",value.c_str());
        return true;
    };
    std::vector<std::string> operands(2);
    std::vector<MessageText> values;
    if(match(introduction,input,0,0,operands,values,intro_operand)) {
        source=concat({
            format(message_source_lookup("conversation.form.t.t","It appears you've got {0} and that's just what I happen to need. "),
                {std::move(values[0])},{"{0}"}),
            format(message_source_lookup("conversation.form.t.t","Say, would it be possible for you to give me {0}, huh?"),
                {std::move(values[1])},{"{0}"})});
        return true;
    }
    // 54A217/54A309 store a reward or the same quantity phrase after the
    // journal's literal player tag. Resolve just the saved operand.
    static const Rule replies[]{
        {"I need all my gear, {0}, and if you do also then so be it. {1} is all I can trade away, if you care.",
         "r",'t',"1","conversation.form.t.pt",
         {"I need all my gear, <plr_identity>, and if you do also then so be it. "," is all I can trade away, if you care."},{0}},
        {"I appreciate your kindness, {0}. So, {1} is what I'm asking.","q",'t',"1","conversation.form.t.pt",
         {"I appreciate your kindness, <plr_identity>. So, "," is what I'm asking."},{0}}
    };
    const auto reply_operand=[](const std::string& value,char kind,MessageText& text) {
        if(kind=='q') return equipment_quantity(value,kind,text);
        if(!windows_conversation_sources::parse_impl(value,'t',text,true) ||
           text.kind==Kind::unavailable) text=original(value);
        return true;
    };
    operands.resize(1);
    for(const auto& reply:replies) {
        if(!match(reply,input,0,0,operands,values,reply_operand)) continue;
        source=format(message_source_lookup(reply.domain.c_str(),reply.source.c_str()),
            {original("<plr_identity>"),std::move(values.front())},{"{0}","{1}"});
        return true;
    }
    return false;
}

Status lend_body(const NativeEvent& e) {
    // Both loops hold ESI at the selected record's control string. The native
    // sprintf immediately upstream takes ESI-1E0 as the complete saved text,
    // and EDX still points to its original quoted paragraph with two breaks.
    const auto* original=ptr<const char>(e.frame->esi-0x1E0);
    const auto input=message_source_utf8(original);
    MessageText source;
    using namespace windows_message_history;
    if(!equipment_source(input,source) &&
       !robber_quest_reply(input,source) && !robber_quest_contact(input,source) &&
       !robber_quest_activity(input,source) && !robber_quest_witness(input,source) &&
       !robber_quest_region(input,false,source) && !robber_quest_region(input,true,source) &&
       !windows_conversation_sources::parse_impl(input,'t',source,true)) return Status::ok;
    std::string utf8;
    auto status=message_project_source(source,true,utf8);
    if(status==Status::unavailable) return Status::ok;
    if(status!=Status::ok) return status;
    // Keep the game's two paragraph breaks, including the one consumed by
    // the next block's native height calculation.
    utf8="“"+utf8+"”<br><br>";
    std::vector<char> encoded;
    status=encode_component_original(utf8.c_str(),encoded);
    return status==Status::ok ? lend_words(e,encoded) : status;
}

Status lend_button(const NativeEvent& e) {
    const auto* original=ptr<const char>(e.arguments[2]);
    const auto* caption=std::strchr(original,'.')+1;
    std::vector<char> encoded;
    const auto status=translate(TextComponent::message_value,caption,"quest.journal",encoded);
    if(status==Status::unavailable) return Status::ok;
    if(status!=Status::ok) return status;
    encoded.insert(encoded.begin(),original,caption);
    // CFD10 keeps its EDX action and uses the same display string for the
    // rendered button and its native hit rectangle.
    return lend_text(e,encoded,e.arguments[2],Scope::allocation);
}

Status dispatch(const NativeEvent& e,DispatchResult&,bool& handled) {
    const bool format=e.id>=format_first && e.id<format_first+std::size(formats);
    const bool text=e.id>=text_first && e.id<text_first+std::size(texts);
    const bool button=e.id>=button_first && e.id<button_first+std::size(buttons);
    handled=format || text || button || e.id==region_copy || e.id==body ||
        e.id==linked_body || e.id==list_help;
    if(!handled || !chinese_enabled) return Status::ok;
    if(format && e.phase==NativePhase::after)
        bind_format(e,static_cast<Format>(e.id-format_first));
    if(text && e.phase==NativePhase::before)
        return draw_text(e,static_cast<Text>(e.id-text_first));
    if(e.phase==NativePhase::before) {
        if(button) return lend_button(e);
        if(e.id==body || e.id==linked_body) return lend_body(e);
        if(e.id==list_help) begin(e,Scope::quest_journal_help);
    }
    if(e.id==region_copy) {
        const auto* original=ptr<const char>(e.frame->eax);
        message_bind_copy(ptr<char>(e.frame->ebp-0x40C),original,message_source_bound(original));
    }
    return Status::ok;
}
}
