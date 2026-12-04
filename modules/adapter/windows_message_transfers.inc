// 455060 returns its selected-item explanation through 6F2C30. Native copy
// loops preserve the English buffer; these entry points propagate only its
// source expression. 458D57 later consumes this exact native output owner.
namespace windows_message_transfers {
enum Hook:u32 {literal_copy=0xec00,literal_without_marker,
    stack_copy_first,stack_copy_second,stack_copy_third,stack_copy_fourth,
    stack_without_marker_first,stack_without_marker_second,
    stack_without_marker_third,stack_without_marker_fourth,
    resource_copy_first,resource_copy_second,resource_copy_third,
    resource_without_marker_first,resource_without_marker_second,resource_without_marker_third,
    row_copy=0xec20,bedding_default,bedding_plentiful,bedding_some,bedding_additional,
    projectile_first,projectile_second,projectile_third,projectile_fourth,
    fell_big_tree,fell_small_tree,fell_small_branch,
    plant_first=0xec30,plant_second,plant_last,plant_space,projectile_record,projectile_period,
    healing_name,healing_eases,healing_complete,projectile_period_visible,projectile_period_deflected,
    fish_default,fish_hear_copy,bodypart_copy,work_item_copy_one,work_item_copy_many,
    movedodge_moving,movedodge_still,
    tanning_start,tanning_done,rinse_start,rinse_done,soften_start,hidework_done_copy,
    requirement_clean_activity,requirement_plant_activity,requirement_sinew_activity,
    requirement_recipe_copy,requirement_recipe_format,requirement_handcraft_copy,soften_done,
    encounter_lowercase,
    harvested_copy=0xec50,crafting_unfinished_copy,creature_state_list_copy,creature_looks_uppercase,
    creature_wield_source_first,creature_wield_source_second,creature_wield_upper_first,creature_wield_upper_second,
    creature_injury_resource_copy,creature_injury_uppercase,
    creature_leg_copy_first,creature_leg_copy_second,creature_leg_copy_third,creature_leg_copy_fourth,
    creature_leg_result_copy,creature_pronoun_copy,creature_pronoun_uppercase,
    creature_heading_source_first,creature_heading_source_second,
    creature_heading_parser_first,creature_heading_parser_second,
    creature_profile_copy,creature_profile_uppercase,
    creature_panel_title,creature_preview_summary,hud_place_gloss_copy};
struct SelectedCopy {u32 id,site,offset;};
const SelectedCopy selected_copies[]={
    {row_copy,0x1bf14,0x40c},
    {bedding_default,0xd9ef0,0x40c},{bedding_plentiful,0xda07d,0x40c},
    {bedding_some,0xda0a7,0x40c},{bedding_additional,0xda116,0x40c},
    {projectile_first,0x12b727,0x4dc},{projectile_second,0x12b78b,0x4dc},
    {projectile_third,0x12b847,0x4dc},{projectile_fourth,0x12b91b,0x4dc},
    // 5197A0 copies the selected tree-felling resource to EBP-80Ch;
    // 519F1A passes that same buffer to the native visibility dispatcher.
    {fell_big_tree,0x119989,0x80c},{fell_small_tree,0x119afa,0x80c},
    {fell_small_branch,0x119bc5,0x80c}
};
void append_hooks(std::vector<HookSpec>& hooks) {
    using native_name_input::instruction;
    using native_name_input::native_call;
    for(const auto pair:{std::pair<u32,u32>{literal_copy,0x56881},
                         {literal_without_marker,0x568b0}}) {
        auto hook=instruction(pair.first,pair.second,{0x8a,0x81,0,0,0,0});
        const auto source=address(at<char>(pair.first==literal_copy ? 0x195d34 : 0x195d35));
        std::memcpy(hook.expected+2,&source,4);hooks.push_back(hook);
    }
    const u32 full_stack[]={0x56c30,0x56d20,0x56e10,0x56f20};
    const u32 stripped_stack[]={0x56c70,0x56d60,0x56e50,0x56f60};
    for(u32 index=0;index<4;++index) {
        hooks.push_back(instruction(stack_copy_first+index,full_stack[index],{0x8a,0x84,0x0c,0x98,7,0,0}));
        hooks.push_back(instruction(stack_without_marker_first+index,stripped_stack[index],{0x8a,0x84,0x0c,0x99,7,0,0}));
    }
    const u32 full_resource[]={0x56cb0,0x56da0,0x56eb1};
    const u32 stripped_resource[]={0x56cea,0x56dda,0x56eea};
    const auto destination=address(at<char>(0x2f2c30));
    for(u32 index=0;index<3;++index) {
        for(const auto pair:{std::pair<u32,u32>{resource_copy_first+index,full_resource[index]},
                             {resource_without_marker_first+index,stripped_resource[index]}}) {
            auto hook=instruction(pair.first,pair.second,{0xba,0,0,0,0});
            std::memcpy(hook.expected+1,&destination,4);hooks.push_back(hook);
        }
    }
    for(const auto& copy:selected_copies) {
        auto hook=instruction(copy.id,copy.site,{0x8d,0x95,0,0,0,0});
        const u32 offset=0u-copy.offset;std::memcpy(hook.expected+2,&offset,4);hooks.push_back(hook);
    }
    for(const auto pair:{std::pair<u32,u32>{plant_first,0x3249},
                         {plant_second,0x3298},{plant_last,0x3318},
                         {healing_name,0xd7d28}})
        hooks.push_back(instruction(pair.first,pair.second,{0x8b,0xca,0xc1,0xe9,0x02}));
    auto space=instruction(plant_space,0x32ba,{0x66,0xa1,0,0,0,0});
    const auto space_source=address(at<char>(0x18c8c0));
    std::memcpy(space.expected+2,&space_source,4);hooks.push_back(space);
    hooks.push_back(instruction(projectile_record,0x12b940,{0x8a,0x84,0x15,0x24,0xfb,0xff,0xff}));
    const auto period_source=address(at<char>(0x19285c));
    for(const auto pair:{std::pair<u32,u32>{projectile_period,0x4e74b},
                         {projectile_period_visible,0x1300a1},{projectile_period_deflected,0x13031a}}) {
        auto period=instruction(pair.first,pair.second,{0x66,0xa1,0,0,0,0});
        std::memcpy(period.expected+2,&period_source,4);hooks.push_back(period);
    }
    auto eases=instruction(healing_eases,0xd7d93,{0xbe,0,0,0,0});
    const auto eases_source=address(at<char>(0x1a54e0));
    std::memcpy(eases.expected+1,&eases_source,4);hooks.push_back(eases);
    auto healed=instruction(healing_complete,0xd7daa,{0xa1,0,0,0,0});
    const auto healed_source=address(at<char>(0x1a54fc));
    std::memcpy(healed.expected+1,&healed_source,4);hooks.push_back(healed);
    // 432834 starts the two-instruction native "fish" local initialization;
    // 43288E begins copying the selected audible splash resource.
    auto fish=instruction(fish_default,0x32834,{0x89,0x45,0x90,0xa0,0,0,0,0});
    const auto fish_last=address(at<char>(0x1931c0));
    std::memcpy(fish.expected+4,&fish_last,4);hooks.push_back(fish);
    hooks.push_back(instruction(fish_hear_copy,0x3288e,{0x8d,0x95,0x90,0xfb,0xff,0xff}));
    // 4D4774 copies the selected BODYPART resource to 635B330, the actual
    // 4D4600 return buffer used by cold, frostbite and injury formatters.
    if(windows_build::is_3891()) {
        auto bodypart=instruction(bodypart_copy,0xd4774,{0xba,0,0,0,0});
        const auto bodypart_destination=address(at<char>(0x5f5b330));
        std::memcpy(bodypart.expected+1,&bodypart_destination,4);hooks.push_back(bodypart);
        // 490190 starts the original 48E3D0 gloss copy to EBP-1A8.
        hooks.push_back(instruction(hud_place_gloss_copy,0x90190,{0x8d,0x95,0x58,0xfe,0xff,0xff}));
    }
    // 5070F0 returns a ring buffer after copying either 452640 result.
    hooks.push_back(instruction(work_item_copy_one,0x1072a7,{0x8b,0xb5,0xf0,0xf7,0xff,0xff}));
    hooks.push_back(instruction(work_item_copy_many,0x1072e0,{0x8b,0xb5,0xf0,0xf7,0xff,0xff}));
    for(const auto pair:{std::pair<u32,u32>{movedodge_moving,0x12aaa2},
                         {movedodge_still,0x12abd0}}) {
        auto suffix=instruction(pair.first,pair.second,{0xa1,0,0,0,0});
        const auto source=address(at<char>(pair.first==movedodge_moving ? 0x1b07a0 : 0x1b078c));
        std::memcpy(suffix.expected+1,&source,4);hooks.push_back(suffix);
    }
    // 51EB90 selects a resource for the immediate start message and, for
    // tanning/rinsing, another for the native completion record.
    for(const auto pair:{std::pair<u32,u32>{tanning_start,0x11ef98},
                         {tanning_done,0x11efb8},{rinse_start,0x11eff6},
                         {rinse_done,0x11f017},{soften_start,0x11f049}}) {
        auto hook=instruction(pair.first,pair.second,{0x8d,0x94,0x24,0,0,0,0});
        const u32 offset=(pair.first==tanning_done || pair.first==rinse_done) ? 0xd48 : 0xc18;
        std::memcpy(hook.expected+3,&offset,4);hooks.push_back(hook);
    }
    hooks.push_back(instruction(hidework_done_copy,0x11f6e0,{0x8a,0x84,0x0c,0x48,0x0d,0,0}));
    // Softening selects HIDEWORK_SOFTEN_DONE into the same completion buffer.
    hooks.push_back(instruction(soften_done,0x11f3e6,{0x8d,0x94,0x24,0x48,0x0d,0,0}));
    // These three callers copy the actual 563190 activity into their local
    // requirement title before 46B760 later displays that title.
    for(const auto pair:{std::pair<u32,u32>{requirement_clean_activity,0x11e5d7},
                         {requirement_plant_activity,0x120e67},
                         {requirement_sinew_activity,0x121440}}) {
        auto hook=instruction(pair.first,pair.second,{0x8d,0x94,0x24,0,0,0,0});
        const u32 offset=pair.first==requirement_clean_activity ? 0xb88 : 0xb90;
        std::memcpy(hook.expected+3,&offset,4);hooks.push_back(hook);
    }
    // 43846C copies 4D3DB0's uppercase recipe title; 438495 supplies that
    // same native result to the optional " - %d PORTIONS" formatter.
    hooks.push_back(instruction(requirement_recipe_copy,0x3846c,{0x8d,0x95,0x28,0xff,0xff,0xff}));
    hooks.push_back(instruction(requirement_recipe_format,0x38495,{0x50,0x8d,0x85,0x28,0xff,0xff,0xff}));
    // 4418B6 copies the selected 440000 recipe title into the 46B760 title.
    hooks.push_back(instruction(requirement_handcraft_copy,0x418b6,{0x8a,0x84,0x0d,0xc0,0xfe,0xff,0xff}));
    // 42C8B0 lowercases the same buffer returned and bound by 55EE90.
    hooks.push_back(instruction(encounter_lowercase,0x2c8b6,
        {0x83,0xc4,0x0c,0x50,0x8d,0x84,0x24,0x9c,0,0,0}));
    // 44C9B0 copies these two selected resources to the same EBP-408h
    // message buffer; the alternative withered branch writes a literal.
    if(windows_build::is_3891()) {
        hooks.push_back(instruction(harvested_copy,0x4cabe,{0x8d,0x95,0xf8,0xfb,0xff,0xff}));
        hooks.push_back(instruction(crafting_unfinished_copy,0x4cb4d,{0x8d,0x95,0xf8,0xfb,0xff,0xff}));
        hooks.push_back(instruction(creature_state_list_copy,0xaf07a,{0x8d,0x94,0x24,0x08,0x03,0,0}));
        hooks.push_back(instruction(creature_looks_uppercase,0xaf0e6,{0x8d,0x94,0x24,0xb8,0xff,0,0}));
        hooks.push_back(instruction(creature_wield_source_first,0xaf139,{0x8b,0xf0,0x0f,0xb6,0x0e}));
        hooks.push_back(instruction(creature_wield_source_second,0xaf187,{0x8b,0xf0,0x0f,0xb6,0x0e}));
        hooks.push_back(instruction(creature_wield_upper_first,0xaf146,{0x8d,0x84,0x24,0xb8,0xff,0,0}));
        hooks.push_back(instruction(creature_wield_upper_second,0xaf194,{0x8d,0x84,0x24,0xb8,0xff,0,0}));
        hooks.push_back(instruction(creature_injury_resource_copy,0xaf2b7,{0x8d,0x94,0x24,0xb8,0x03,0x01,0}));
        hooks.push_back(instruction(creature_injury_uppercase,0xaf2e6,{0x8d,0x84,0x24,0xb8,0x03,0x01,0}));
        const auto leg_owner=address(at<char>(0x5f5af30));
        constexpr u32 leg_copies[]{0xdc511,0xdc545,0xdc575,0xdc5a5};
        for(u32 i=0;i<std::size(leg_copies);++i) {
            auto copy=instruction(creature_leg_copy_first+i,leg_copies[i],{0xba,0,0,0,0});
            std::memcpy(copy.expected+1,&leg_owner,4);hooks.push_back(copy);
        }
        hooks.push_back(instruction(creature_leg_result_copy,0xaf3a8,{0x8d,0x94,0x24,0xb8,0xff,0,0}));
        hooks.push_back(instruction(creature_pronoun_copy,0xaf3dd,{0x8d,0x94,0x24,0xb8,0x03,0x01,0}));
        hooks.push_back(instruction(creature_pronoun_uppercase,0xaf40c,{0x8d,0x94,0x24,0xb8,0x03,0x01,0}));
        hooks.push_back(instruction(creature_heading_source_first,0xaf48b,{0x8b,0xf0,0x0f,0xb6,0x0e}));
        hooks.push_back(instruction(creature_heading_source_second,0xaf694,{0x8b,0xf0,0x0f,0xb6,0x0e}));
        hooks.push_back(native_call(creature_heading_parser_first,0xaf4a0,0x162300,0));
        hooks.push_back(native_call(creature_heading_parser_second,0xaf6a9,0x162300,0));
        hooks.push_back(instruction(creature_profile_copy,0xaed1a,{0x8d,0x94,0x24,0xb8,0xff,0,0}));
        hooks.push_back(instruction(creature_profile_uppercase,0xaed4e,{0x8d,0x94,0x24,0xb8,0xff,0,0}));
        auto title=instruction(creature_panel_title,0xb055b,{0x8d,0xb1,0,0,0,0});
        const auto description=address(at<char>(0x5d51408));
        std::memcpy(title.expected+2,&description,4);hooks.push_back(title);
        hooks.push_back(instruction(creature_preview_summary,0x3cbcb,{0x8d,0x95,0x2c,0xff,0xff,0xff}));
    }
}
void append(char* destination,const char* input,MessageText tail) {
    const auto previous=message_source_bound(destination);
    const std::string english=std::string(destination)+input;
    message_bind_copy(destination,english.c_str(),native_message_source::concat({previous,std::move(tail)}));
}
bool profile_initial_uppercase(MessageText& source,const std::string& before,const std::string& after) {
    if(source.original.compare(0,before.size(),before)!=0) return false;
    using native_message_source::Kind;
    switch(source.kind) {
    case Kind::original:
        source.original.replace(0,before.size(),after);return true;
    case Kind::lookup:
        // Preserve the original lookup key; its Chinese value has no case.
        return true;
    case Kind::concat:
        for(auto& child:source.children) if(!child.original.empty()) {
            if(!profile_initial_uppercase(child,before,after)) return false;
            source.original.replace(0,before.size(),after);return true;
        }
        return false;
    case Kind::format:
        if(source.children[0].original.compare(0,source.syntax[0].size(),source.syntax[0])==0 &&
           !profile_initial_uppercase(source.children[1],before,after)) return false;
        source.original.replace(0,before.size(),after);return true;
    case Kind::unavailable:return false;
    default:return false;
    }
}
Status dispatch(const NativeEvent& event,DispatchResult&,bool& handled) {
    handled=(event.id>=literal_copy && event.id<=resource_without_marker_third) ||
        (event.id>=row_copy && event.id<=fell_small_branch) ||
        (event.id>=plant_first && event.id<=encounter_lowercase) ||
        event.id==harvested_copy || event.id==crafting_unfinished_copy ||
        event.id==creature_state_list_copy || event.id==creature_looks_uppercase ||
        (event.id>=creature_wield_source_first && event.id<=hud_place_gloss_copy);
    if(!handled)return Status::ok;
    if(event.id==creature_heading_parser_first || event.id==creature_heading_parser_second) {
        if(event.phase==NativePhase::before) {
            const auto* input=ptr<char>(event.frame->edx);
            auto source=windows_messages::values.at(address(input)).text;
            message_bind_source(input,native_message_source::concat({std::move(source)}));
        }
        return Status::ok;
    }
    if(event.phase!=NativePhase::inline_before)return Status::ok;
    if(event.id==hud_place_gloss_copy) {
        const auto* input=ptr<char>(event.frame->eax);
        message_bind_copy(ptr<char>(event.frame->ebp-0x1a8),input,message_source_bound(input));
        return Status::ok;
    }
    if(event.id==creature_panel_title) {
        const auto* input=ptr<char>(address(at<char>(0x5d51408))+event.frame->ecx);
        message_bind_source(input,message_source_lookup("npc",input));
        return Status::ok;
    }
    if(event.id==creature_preview_summary) {
        const auto caller=*ptr<const u32>(event.frame->ebp+4)-static_cast<u32>(host->image_base);
        if(caller==0xb06a8 || caller==0xfcae5) {
            const auto* input=ptr<char>(event.frame->ecx);
            message_bind_copy(ptr<char>(event.frame->ebp-0xd4),input,
                message_source_lookup(caller==0xb06a8 ? "creature.profile.ui" :
                    "encyclopedia.preview.input",input));
        }
        return Status::ok;
    }
    if(event.id==creature_heading_source_first || event.id==creature_heading_source_second) {
        const auto* input=ptr<char>(event.frame->eax);
        message_bind_source(input,message_source_bound(input));
        return Status::ok;
    }
    if(event.id==creature_profile_copy) {
        const auto* input=ptr<char>(event.frame->eax);
        message_bind_copy(ptr<char>(event.frame->esp+0xffb8),input,message_source_bound(input));
        return Status::ok;
    }
    if(event.id==creature_profile_uppercase) {
        const auto* input=ptr<char>(event.frame->esp+0xffb8);
        auto source=windows_messages::values.at(address(input)).text;
        const auto actual=message_source_utf8(input);
        if(source.original!=actual) {
            auto before_end=source.original.size(),after_end=actual.size();
            while(before_end && after_end && source.original[before_end-1]==actual[after_end-1]) {
                --before_end;--after_end;
            }
            const auto before=source.original.substr(0,before_end),after=actual.substr(0,after_end);
            if(!profile_initial_uppercase(source,before,after))
                source=native_message_source::unavailable(actual);
        }
        message_bind_source(input,native_message_source::concat({std::move(source)}));
        return Status::ok;
    }
    if(event.id==creature_state_list_copy) {
        const auto* input=ptr<char>(event.frame->eax);
        message_bind_copy(ptr<char>(event.frame->esp+0x308),input,message_source_bound(input));
        return Status::ok;
    }
    if(event.id==creature_looks_uppercase) {
        // 4AF0C3 bound this exact buffer; the intervening native toupper
        // changed its first byte before the page adds the phrase to its words.
        const auto* input=ptr<char>(event.frame->esp+0xffb8);
        auto source=windows_messages::values.at(address(input)).text;
        message_bind_source(input,std::move(source));
        return Status::ok;
    }
    if(event.id==creature_wield_source_first || event.id==creature_wield_source_second) {
        const auto* input=ptr<char>(event.frame->eax);
        message_bind_source(input,message_source_bound(input));
        return Status::ok;
    }
    if(event.id==creature_wield_upper_first || event.id==creature_wield_upper_second) {
        const auto* input=ptr<char>(event.frame->esi);
        auto source=windows_messages::values.at(address(input)).text;
        message_bind_source(input,native_message_source::concat({std::move(source)}));
        return Status::ok;
    }
    if(event.id==creature_injury_resource_copy) {
        const auto* input=ptr<char>(event.frame->eax);
        message_bind_copy(ptr<char>(event.frame->esp+0x103b8),input,message_source_bound(input));
        return Status::ok;
    }
    if(event.id==creature_injury_uppercase) {
        const auto* input=ptr<char>(event.frame->esp+0x103b8);
        auto source=windows_messages::values.at(address(input)).text;
        message_bind_source(input,native_message_source::concat({std::move(source)}));
        return Status::ok;
    }
    if(event.id>=creature_leg_copy_first && event.id<=creature_leg_copy_fourth) {
        const auto* input=ptr<char>(event.frame->eax);
        message_bind_copy(at<char>(0x5f5af30),input,message_source_bound(input));
        return Status::ok;
    }
    if(event.id==creature_leg_result_copy || event.id==creature_pronoun_copy) {
        const auto* input=ptr<char>(event.frame->eax);
        const auto offset=event.id==creature_leg_result_copy ? 0xffb8u : 0x103b8u;
        auto source=event.id==creature_pronoun_copy ?
            message_source_lookup("creature.leg-subject",input) : message_source_bound(input);
        message_bind_copy(ptr<char>(event.frame->esp+offset),input,std::move(source));
        return Status::ok;
    }
    if(event.id==creature_pronoun_uppercase) {
        const auto* input=ptr<char>(event.frame->esp+0x103b8);
        auto source=windows_messages::values.at(address(input)).text;
        message_bind_source(input,native_message_source::concat({std::move(source)}));
        return Status::ok;
    }
    if(event.id==harvested_copy || event.id==crafting_unfinished_copy) {
        const auto* input=ptr<char>(event.frame->eax);
        message_bind_copy(ptr<char>(event.frame->ebp-0x408),input,message_source_bound(input));
        return Status::ok;
    }
    if(event.id==fish_default) {
        message_bind_copy(ptr<char>(event.frame->ebp-0x70),"fish",
            message_source_lookup("material.word","fish"));
        return Status::ok;
    }
    if(event.id==fish_hear_copy) {
        const auto* input=ptr<char>(event.frame->eax);
        message_bind_copy(ptr<char>(event.frame->ebp-0x470),input,message_source_bound(input));
        return Status::ok;
    }
    if(event.id==bodypart_copy) {
        const auto* input=ptr<char>(event.frame->eax);
        message_bind_copy(at<char>(0x5f5b330),input,message_source_bound(input));
        return Status::ok;
    }
    if(event.id==work_item_copy_one || event.id==work_item_copy_many) {
        const auto* input=ptr<char>(event.frame->eax);
        message_bind_copy(ptr<char>(*ptr<u32>(event.frame->ebp-0x810)),input,message_source_bound(input));
        return Status::ok;
    }
    if(event.id==movedodge_moving || event.id==movedodge_still) {
        const auto* input=at<char>(event.id==movedodge_moving ? 0x1b07a0 : 0x1b078c);
        append(ptr<char>(event.frame->ebp-0x40c),input,message_source_lookup("debug.movement",input));
        return Status::ok;
    }
    if(event.id>=tanning_start && event.id<=soften_start) {
        const auto* input=ptr<char>(event.frame->eax);
        const u32 offset=(event.id==tanning_done || event.id==rinse_done) ? 0xd48 : 0xc18;
        message_bind_copy(ptr<char>(event.frame->esp+offset),input,message_source_bound(input));
        return Status::ok;
    }
    if(event.id==soften_done) {
        const auto* input=ptr<char>(event.frame->eax);
        message_bind_copy(ptr<char>(event.frame->esp+0xd48),input,message_source_bound(input));
        return Status::ok;
    }
    if(event.id==encounter_lowercase) {
        auto* input=ptr<char>(event.frame->eax);
        auto source=windows_messages::values.at(event.frame->eax).text;
        message_bind_source(input,std::move(source));
        return Status::ok;
    }
    if(event.id==hidework_done_copy) {
        if(event.frame->ecx==0) {
            const auto* input=ptr<char>(event.frame->esp+0xd48);
            message_bind_copy(ptr<char>(event.frame->esp+0x35c),input,message_source_bound(input));
        }
        return Status::ok;
    }
    if(event.id>=requirement_clean_activity && event.id<=requirement_sinew_activity) {
        const auto* input=ptr<char>(event.frame->eax);
        const u32 offset=event.id==requirement_clean_activity ? 0xb88 : 0xb90;
        message_bind_copy(ptr<char>(event.frame->esp+offset),input,message_source_bound(input));
        return Status::ok;
    }
    if(event.id==requirement_recipe_copy || event.id==requirement_recipe_format) {
        const auto* input=ptr<char>(event.frame->eax);
        auto title=message_source_lookup("handcraft.work.activity",input);
        if(event.id==requirement_recipe_copy)
            message_bind_copy(ptr<char>(event.frame->ebp-0xd8),input,std::move(title));
        else message_bind_source(input,std::move(title));
        return Status::ok;
    }
    if(event.id==requirement_handcraft_copy) {
        if(event.frame->ecx==0) {
            const auto* input=ptr<char>(event.frame->ebp-0x140);
            message_bind_copy(ptr<char>(event.frame->ebp-0xd8),input,message_source_lookup("menu.recipe",input));
        }
        return Status::ok;
    }
    if(event.id>=row_copy && event.id<=fell_small_branch) {
        const auto& copy=selected_copies[event.id-row_copy];
        const auto* input=ptr<char>(event.frame->eax);
        message_bind_copy(ptr<char>(event.frame->ebp-copy.offset),input,message_source_bound(input));
        return Status::ok;
    }
    if(event.id>=plant_first) {
        if(event.id<=plant_last) {
            const auto* input=ptr<char>(event.frame->esi);
            append(ptr<char>(event.frame->ebp-0x408),input,message_source_bound(input));
        } else if(event.id==plant_space) {
            const auto* input=at<char>(0x18c8c0);
            append(ptr<char>(event.frame->ebp-0x408),input,native_message_source::original(input));
        } else if(event.id==projectile_record) {
            if(event.frame->edx!=0)return Status::ok;
            const auto* input=ptr<char>(event.frame->ebp-0x4dc);
            message_bind_copy(at<char>(0xa211b78),input,message_source_bound(input));
        } else if(event.id==projectile_period || event.id==projectile_period_visible || event.id==projectile_period_deflected) {
            const auto* input=at<char>(0x19285c);
            append(at<char>(0xa211b78),input,native_message_source::original(input));
        } else if(event.id==healing_name) {
            const auto* input=ptr<char>(event.frame->esi);
            const std::string english=std::string(":@")+input;
            message_bind_copy(ptr<char>(event.frame->ebp-0x70),english.c_str(),
                native_message_source::concat({native_message_source::original(":@"),message_source_bound(input)}));
        } else {
            const auto* input=at<char>(event.id==healing_eases ? 0x1a54e0 : 0x1a54fc);
            append(ptr<char>(event.frame->ebp-0x70),input,message_source_lookup("healing-tail",input));
        }
        return Status::ok;
    }
    const char* input;
    bool stripped;
    if(event.id<=literal_without_marker) {
        // The native backedge targets the same complete MOV instruction.
        // Capture only its actual first iteration, before any byte is copied.
        if(event.frame->ecx!=0)return Status::ok;
        input=at<char>(0x195d34);stripped=event.id==literal_without_marker;
    } else if(event.id<=stack_without_marker_fourth) {
        if(event.frame->ecx!=0)return Status::ok;
        input=ptr<char>(event.frame->esp+0x798);stripped=event.id>=stack_without_marker_first;
    } else {
        input=ptr<char>(event.frame->esi);stripped=event.id>=resource_without_marker_first;
    }
    auto source=message_source_bound(input);
    if(stripped)source=native_message_source::without_initial_marker(std::move(source));
    if(event.id>=stack_copy_first && event.id<=stack_without_marker_fourth) {
        // 455060 copies the formatted ITEM_* explanation to 6F2C30; the
        // trade caller can consume this actual source at 5384A2.
        source=native_message_source::concat({std::move(source)});
        source.key="trade-inventory-error.native";
    }
    message_bind_copy(at<char>(0x2f2c30),input+(stripped ? 1 : 0),std::move(source));
    return Status::ok;
}
}
