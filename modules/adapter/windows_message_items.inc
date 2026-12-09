// PE 3.89 item-name construction companions. The original branches, buffers,
// descriptors, formatting and case conversion remain owned by the game.
// Evidence: settlement-value-producers-ghidra.c and
// settlement-item-builders-disassembly.txt. No UI layout is stored here.
namespace windows_message_values {
void observe_value(u32 callsite,u32 producer,const char* owner,const MessageText& source);
}
namespace windows_message_items {
enum Hook : u32 {
    enter_name=0xd000,enter_quantity,finish_name,finish_corpse,finish_quantity,
    clear_quality,stale_quality,spoiled_quality,rotten_quality,
    water_name,milk_name,leash_append,wood_hook,iron_hook,bone_hook,no_hook,no_string,
    alternate_name,flora_append,discard_length_quantity,quantity_ready,
    base_format,tree_format,trunk_format,block_format,winter_format,
    leash_format,tied_format,leash_id_format,flora_format,complete_format,
    burning_format,container_format,feet_format,portion_format,length_format,count_format
};
enum class Kind : u32 { name,quantity };
struct Frame {
    Kind kind{};
    u32 callsite{};
    u32 pending_owner{};
    Status status=Status::ok;
    std::string base_source;
    MessageText prefix;
    MessageText body;
    MessageText tree;
    MessageText noun;
    MessageText primary;
    MessageText content;
    MessageText container;
    MessageText suffix;
    MessageText unit;
    MessageText pending;
};
std::vector<Frame> frames;
bool quantity_ancestor() {
    return std::any_of(frames.begin(),frames.end(),[](const Frame& frame) {return frame.kind==Kind::quantity;});
}
bool refusal_name_ancestor() {
    return std::any_of(frames.begin(),frames.end(),[](const Frame& frame) {
        return frame.kind==Kind::name && (frame.callsite==0x1373d2 || frame.callsite==0x13740a);
    });
}

void save(std::vector<unsigned char>& state) {
    message_state_write(state,static_cast<u32>(frames.size()));
    for(const auto& frame:frames) {
        message_state_write(state,frame.kind);
        message_state_write(state,frame.callsite);
        message_state_write(state,frame.pending_owner);
        message_state_write(state,frame.status);
        message_state_string(state,frame.base_source);
        for(const auto* text:{&frame.prefix,&frame.body,&frame.tree,
            &frame.noun,&frame.primary,&frame.content,&frame.container,&frame.suffix,
            &frame.unit,&frame.pending}) native_message_source::write(state,*text);
    }
}
void restore(const unsigned char*& state) {
    u32 count{};message_state_read(state,count);frames.resize(count);
    for(auto& frame:frames) {
        message_state_read(state,frame.kind);
        message_state_read(state,frame.callsite);
        message_state_read(state,frame.pending_owner);
        message_state_read(state,frame.status);
        message_state_string(state,frame.base_source);
        for(auto* text:{&frame.prefix,&frame.body,&frame.tree,
            &frame.noun,&frame.primary,&frame.content,&frame.container,&frame.suffix,
            &frame.unit,&frame.pending}) *text=native_message_source::read(state);
    }
}

Status lookup(Frame& frame,const char* domain,const char* source,MessageText& output) {
    output=message_source_lookup(domain,source);return frame.status;
}
Status format(Frame& frame,const char* domain,const char* source,
              const std::vector<std::pair<const char*,MessageText>>& arguments,
              MessageText& output) {
    std::vector<MessageText> values;std::vector<std::string> conversions;
    for(const auto& [specifier,value]:arguments) {values.push_back(value);conversions.emplace_back(specifier);}
    output=native_message_source::format(message_source_lookup(domain,source),std::move(values),std::move(conversions));
    return frame.status;
}
void append(MessageText& destination,const MessageText& value) {
    destination=native_message_source::concat({std::move(destination),value});
}
void material_name(Frame& frame,u32 callsite) {
    // 451D3E copies the native name prefix before the first " wood", then
    // appends the tree and discards the remainder. Translate that exact
    // prefix through the same material grammar used for crafted names.
    if(callsite==0x51d3e) {
        auto lower=frame.base_source;
        for(auto& c:lower) if(c>='A' && c<='Z') c=static_cast<char>(c-'A'+'a');
        const auto boundary=lower.find(" wood");
        if(boundary!=std::string::npos) {
            const auto prefix=frame.base_source.substr(0,boundary);
            MessageText material;
            if(message_material_source(prefix.c_str(),material)==Status::ok) {
                frame.body=native_message_source::format(message_source_lookup("item","%s %s"),
                    {std::move(material),frame.tree},{"%s","%s"});
                return;
            }
        }
    }
    // Native 451C5B / 451D3E replace the selected descriptor's wood atom.
    // The exact descriptor names the immutable Chinese grammar pattern; the
    // English result is supplied by that same native construction on finish.
    MessageText result;result.kind=native_message_source::Kind::format;
    result.children={message_source_lookup("item.wood",frame.base_source.c_str()),frame.tree};
    result.syntax={"%s"};frame.body=std::move(result);
}
// The values observer calls this synchronously after a proven child producer.
// Callsite selects the native copy destination; no English-token inference or
// completed-value cache participates in this association.
void observe_value(u32 callsite,u32 producer,const char*,const MessageText& source) {
    if(frames.empty()) return;
    auto& frame=frames.back();
    if(frame.kind==Kind::name) {
        if(callsite==0x5198f && producer==0x51510) frame.prefix=source;
        if(callsite==0x5189c && producer==0xae750) frame.body=source;
        if(producer==0x15e2c0 && callsite>=0x51b3e && callsite<=0x51d9d) {
            frame.tree=source;
            if(callsite==0x51c5b || callsite==0x51d3e) material_name(frame,callsite);
        }
        if(producer==0xd4020 && callsite==0x525a3) frame.body=source;
        if((producer==0x15eff0 || producer==0x15f400) &&
           callsite>=0x52225 && callsite<=0x52522) frame.noun=source;
    } else {
        if(producer==0xd4020 && callsite==0x52aae) frame.body=source;
        if(producer==0x51770) {
            if(callsite==0x52741) frame.body=frame.primary=source;
            if(callsite==0x527bf) frame.content=source;
            if(callsite==0x527ea) frame.container=source;
        }
        if((producer==0x15eff0 || producer==0x15f400) &&
           callsite>=0x52838 && callsite<=0x52996) frame.noun=source;
        if(callsite==0x52a0a && producer==0x4b800) frame.unit=source;
    }
}

void observe_status(u32 callsite,u32,Status status) {
    if(frames.empty()) return;
    auto& frame=frames.back();
    if((frame.kind==Kind::name && callsite>=0x51770 && callsite<=0x525a3) ||
       (frame.kind==Kind::quantity && callsite>=0x52640 && callsite<=0x52aae))
        frame.status=status;
}

void prepare_input(u32 callsite,u32 producer,const char* owner) {
    if(frames.empty()) return;
    auto& frame=frames.back();
    if(frame.status!=Status::ok) return;
    const bool tree_plural=frame.kind==Kind::name && callsite==0x51df7 && producer==0x15eff0;
    const bool name_case=frame.kind==Kind::name && callsite==0x525a3 && producer==0xd4020;
    const bool quantity_case=frame.kind==Kind::quantity && callsite==0x52aae && producer==0xd4020;
    if(tree_plural || name_case || quantity_case) message_bind_source(owner,frame.body);
}

void append_hooks(std::vector<HookSpec>& hooks) {
    using native_name_input::instruction;
    using native_name_input::native_call;
    auto absolute=[&](u32 id,u32 site,std::initializer_list<unsigned char> bytes,
                      u32 offset,u32 rva) {
        auto hook=instruction(id,site,bytes);
        const auto value=address(at<char>(rva));
        std::memcpy(hook.expected+offset,&value,4);hooks.push_back(hook);
    };
    absolute(enter_name,0x5177c,{0xa1,0,0,0,0},1,0x1e200c);
    absolute(enter_quantity,0x5264c,{0xa1,0,0,0,0},1,0x1e200c);
    hooks.push_back(instruction(finish_name,0x525a8,{0x8b,0x8c,0x24,0xdc,0x0c,0,0}));
    hooks.push_back(instruction(finish_corpse,0x518b7,{0x8b,0x8c,0x24,0xd0,0x0c,0,0}));
    hooks.push_back(instruction(finish_quantity,0x52ab3,{0x8b,0x8c,0x24,0x84,0x0d,0,0}));
    hooks.push_back(instruction(clear_quality,0x519d8,{0x8d,0x84,0x24,0x5c,0x07,0,0}));
    absolute(stale_quality,0x519ec,{0xa1,0,0,0,0},1,0x1957ac);
    absolute(spoiled_quality,0x51a4f,{0xf3,0x0f,0x7e,0x05,0,0,0,0},4,0x1957b4);
    absolute(rotten_quality,0x51a71,{0xa1,0,0,0,0},1,0x1957c0);
    absolute(water_name,0x51e79,{0xa1,0,0,0,0},1,0x18e1d0);
    absolute(milk_name,0x51e68,{0xa1,0,0,0,0},1,0x19358c);
    hooks.push_back(instruction(leash_append,0x51f97,{0x8d,0x94,0x24,0xf0,0x06,0,0}));
    absolute(wood_hook,0x5202a,{0xa1,0,0,0,0},1,0x19584c);
    absolute(iron_hook,0x5206a,{0xa1,0,0,0,0},1,0x195860);
    absolute(bone_hook,0x5209e,{0xa1,0,0,0,0},1,0x195870);
    absolute(no_hook,0x5213f,{0xa1,0,0,0,0},1,0x195880);
    absolute(no_string,0x520ea,{0xa1,0,0,0,0},1,0x195890);
    hooks.push_back(instruction(alternate_name,0x521af,{0x8d,0x8c,0x24,0x71,0x06,0,0}));
    absolute(flora_append,0x5254c,{0x66,0xa1,0,0,0,0},2,0x18c8c0);
    hooks.push_back(instruction(discard_length_quantity,0x529df,{0x8d,0x8c,0x24,0x80,0x05,0,0}));
    hooks.push_back(instruction(quantity_ready,0x52a56,{0x8b,0x44,0x24,0x14,0x0f,0xb6,0x00}));
    struct Site { u32 id,site,words; };
    for(const auto& entry:{
        Site{base_format,0x51a97,3},Site{tree_format,0x51b51,4},
        Site{trunk_format,0x51b8b,3},Site{block_format,0x51db0,3},
        Site{winter_format,0x51e25,3},Site{leash_format,0x51f10,3},
        Site{tied_format,0x51f38,3},Site{leash_id_format,0x51f5f,3},
        Site{flora_format,0x521eb,3},Site{complete_format,0x52599,4},
        Site{burning_format,0x527a0,3},Site{container_format,0x527fc,4},
        Site{feet_format,0x52918,3},Site{portion_format,0x529cc,4},
        Site{length_format,0x52a1d,3},Site{count_format,0x52a88,4}})
        hooks.push_back(native_call(entry.id,entry.site,0x10d0,entry.words));
}

Status finish(const NativeEvent& event) {
    // 3.89.1: each call returns an item name used by a confirmed native
    // message formatter (or its article/work-name producer) immediately.
    static constexpr u32 message_quantity_calls[]{
        0x5395,0x2fa04,0x2fa31,0x2fdf4,0x2fe21,0x3efd5,0x3f02d,
        0x40cc9,0x40d09,0x40f87,0x4447a,0x4448c,0x4c8e6,0x4ed9e,
        0x50451,0x50732,0x50adc,0x511c1,0x54a74,0x54b0a,0x58125,0x58a2c,0x5ae3b,
        0x681e9,0x693b9,0x693d1,0x69599,0x695f6,0x69f02,0x6a077,
        0x6a1ac,0x86e83,0x8ab4d,0xab69a,0xab747,0xaf4e7,0xaf51d,0xaf623,
        0xaf71c,0xb0c32,0xb0d21,0xe8f7b,0xe8fe7,0xe90a2,0x101a3a,
        0x1072a2,0x1072db,0x10775a,0x10792b,0x118ee3,0x11da64,0x120d92,
        0x121c6f,0x12b1dc,0x12c4aa,0x12f2fb,0x12fe2c,0x13b216,
        0x16096f,0x165b0e,
        0x165b77,0x165ed3,
        0x166145,0x167562,0x1677eb,0x16c599,0x177db2,0x17b9e8,0x17bfc6
    };
    static constexpr u32 message_name_calls[]{
        0x2da8,0x42b3,0x4614,0x4626,0x31c33,0x31c81,0x35013,0x350cb,0x3b98d,
        0x40c95,0x43895,0x44445,0x444b9,0x45660,0x47299,0x472e7,0x47309,
        0x475d0,0x476fa,0x47749,0x47a69,0x47a9a,0x4c29a,0x4dcb1,
        0x50afb,0x50b11,0x588f4,0x621a5,0x6223a,0x6226a,0x62898,
        0x67f4a,0x6b277,0x96179,0x961f9,0x11e23c,0x1202db,
        0x131324,0x160952,0x1702c6
    };
    auto frame=std::move(frames.back());frames.pop_back();
    const auto owner=event.frame->eax;
    const auto producer=frame.kind==Kind::name ? 0x51770u : 0x52640u;
    frame.body.original=message_source_utf8(ptr<char>(owner));
    if(frame.status==Status::ok) {
        message_bind_source(ptr<char>(owner),frame.body);
        observe_value(frame.callsite,producer,ptr<char>(owner),frame.body);
        windows_message_values::observe_value(frame.callsite,producer,ptr<char>(owner),frame.body);
    } else {
        // These confirmed display producers consume this exact native name.
        // Translation-unavailable retains the current buffer's real value.
        const bool message_quantity=frame.kind==Kind::quantity &&
               (frame.callsite==0x138121 || frame.callsite==0x13893b ||
                frame.callsite==0x133f95 || frame.callsite==0x133eb7 || frame.callsite==0x1349ef ||
                frame.callsite==0x1c8c5 || frame.callsite==0x13df04 || frame.callsite==0x13ea32 ||
                frame.callsite==0x13ea54 || frame.callsite==0x13fc50 || frame.callsite==0x1395ab ||
                frame.callsite==0x13b799 || frame.callsite==0x1414db || frame.callsite==0x13cd6d ||
                (windows_build::is_3891() && std::find(std::begin(message_quantity_calls),
                    std::end(message_quantity_calls),frame.callsite)!=std::end(message_quantity_calls)));
        const bool message_name=frame.kind==Kind::name &&
               (frame.callsite==0x1373d2 ||
                frame.callsite==0x13740a || frame.callsite==0x137c51 ||
                (windows_build::is_3891() && std::find(std::begin(message_name_calls),
                    std::end(message_name_calls),frame.callsite)!=std::end(message_name_calls)));
        if(frame.status==Status::unavailable && (message_quantity || message_name)) {
            auto original=native_message_source::unavailable(message_source_utf8(ptr<char>(owner)));
            message_bind_source(ptr<char>(owner),original);
            // 440B20 appends the quantity into its result list. 5601C0
            // consumes either name through its active resource-tag scope.
            if(windows_build::is_3891() &&
               ((frame.kind==Kind::quantity && (frame.callsite==0x40f87 || frame.callsite==0x16096f)) ||
                (frame.kind==Kind::name && frame.callsite==0x160952)))
                windows_message_values::observe_value(frame.callsite,producer,ptr<char>(owner),original);
        }
        observe_status(frame.callsite,producer,frame.status);
    }
    return frame.status;
}

Status dispatch(const NativeEvent& event,DispatchResult&,bool& handled) {
    handled=event.id>=enter_name && event.id<=count_format;
    if(!handled) return Status::ok;
    if(event.id==enter_name || event.id==enter_quantity) {
        frames.emplace_back();auto& frame=frames.back();
        frame.kind=event.id==enter_name ? Kind::name : Kind::quantity;
        frame.callsite=*ptr<u32>(event.frame->ebp+4)-address(at<char>(0))-5;
        return Status::ok;
    }
    if(event.id==finish_name || event.id==finish_corpse || event.id==finish_quantity)
        return finish(event);
    auto& frame=frames.back();
    if(frame.status!=Status::ok) return frame.status;
    if(event.id>=base_format) {
        if(event.phase==NativePhase::after) {
            message_bind_source(ptr<char>(frame.pending_owner),frame.pending);
            return frame.status;
        }
        frame.pending_owner=event.arguments[0];
        const auto* source=ptr<char>(event.arguments[1]);
        const auto number=[](u32 word) {return native_message_source::scalar(native_message_source::Scalar::signed32,word,"%d");};
        switch(event.id) {
        case base_format:
            frame.base_source=ptr<char>(event.arguments[2]);
            frame.status=message_crafted_item_source(ptr<unsigned char>(event.arguments[2]-9),
                ptr<char>(event.arguments[2]),frame.body);
            if(frame.status==Status::ok)
                message_bind_source(ptr<char>(event.arguments[2]),frame.body);
            frame.pending=frame.body;break;
        case tree_format:
            format(frame,"item",source,{{"%s",frame.tree},{"%s",frame.body}},frame.pending);
            frame.body=frame.pending;break;
        case trunk_format:case block_format:
            format(frame,"item",source,{{"%s",frame.tree}},frame.pending);
            frame.body=frame.pending;break;
        case winter_format:case burning_format:
            format(frame,"item",source,{{"%s",frame.body}},frame.pending);
            frame.body=frame.pending;break;
        case leash_format:case tied_format: {
            auto npc=message_source_bound(ptr<char>(event.arguments[2]));
            if(frame.status==Status::ok)
                format(frame,"item",source,{{"%s",npc}},frame.pending);
            frame.suffix=frame.pending;break;
        }
        case leash_id_format:
            format(frame,"item",source,{{"%d",number(event.arguments[2])}},frame.pending);
            append(frame.suffix,frame.pending);break;
        case flora_format:
            lookup(frame,"nameatom",ptr<char>(event.arguments[2]),frame.body);
            frame.pending=frame.body;break;
        case complete_format:
            frame.body=native_message_source::concat({frame.prefix,std::move(frame.body)});
            frame.pending=frame.body;break;
        case container_format:
            format(frame,"item",source,{{"%s",frame.container},{"%s",frame.content}},frame.pending);
            frame.body=frame.pending;break;
        case feet_format:
            format(frame,"item",source,{{"%d",number(event.arguments[2])}},frame.pending);
            frame.noun=frame.pending;break;
        case portion_format:
            format(frame,"item.portion",source,{{"%s",frame.noun},{"%s",frame.primary}},frame.pending);
            frame.body=frame.pending;break;
        case length_format:
            format(frame,"item",source,{{"%s",frame.unit}},frame.pending);
            append(frame.body,frame.pending);break;
        case count_format:
            format(frame,"item",source,{{"%d",number(event.arguments[2])},{"%s",frame.body}},frame.pending);
            frame.body=frame.pending;break;
        }
        return frame.status;
    }
    switch(event.id) {
    case clear_quality:frame.prefix={};break;
    case stale_quality:lookup(frame,"item","stale",frame.prefix);break;
    case spoiled_quality:lookup(frame,"item","Spoiled ",frame.prefix);break;
    case rotten_quality:lookup(frame,"item","Rotten ",frame.prefix);break;
    case water_name:lookup(frame,"item","water",frame.body);break;
    case milk_name:lookup(frame,"item","milk",frame.body);break;
    case leash_append:append(frame.body,frame.suffix);break;
    case wood_hook:case iron_hook:case bone_hook:case no_hook:case no_string: {
        const char* source=event.id==wood_hook ? " with wooden hook" :
            event.id==iron_hook ? " with iron hook" : event.id==bone_hook ? " with bone hook" :
            event.id==no_hook ? " with no hook" : " with no string";
        MessageText suffix;lookup(frame,"item",source,suffix);append(frame.body,suffix);break;
    }
    case alternate_name:
        lookup(frame,"item.alternate",ptr<char>(event.frame->esp+0x671),frame.body);break;
    case flora_append:append(frame.body,frame.noun);break;
    case discard_length_quantity:frame.body=frame.primary;break;
    case quantity_ready:
        message_bind_source(ptr<char>(*ptr<u32>(event.frame->esp+0x14)),frame.body);break;
    }
    return frame.status;
}
}
