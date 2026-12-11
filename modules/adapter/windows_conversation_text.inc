// Windows 3.89.1: AD4F0's existing neutral NPC source now reaches both
// native conversation name consumers. See 20261111-chat-ui-native.md.
Status bind_conversation_text(const NativeEvent& event,u32& input) {
    const auto* original=ptr<const char>(input);
    const auto source=windows_inventory::expression(original,windows_messages::values.at(input).text);
    // Keep the native title's text scope even when the actual title remains
    // untranslated and unicode_title does not need to borrow a new string.
    begin(event,Scope::titled_panel);
    if(!chinese_enabled) return native_conversation_language::unicode_title(event,input);
    std::vector<char> encoded;
    auto status=native_text_resource::resolve_source(source,resolve_display_text,encode_component_original,encoded);
    if(status==Status::unavailable) {
        // The complete native title can contain single-byte Nordic letters.
        // Encode that same input for the Chinese text consumer on failure.
        std::string utf8;
        status=decode_parser_original(original,utf8);
        if(status==Status::ok) status=encode_component_original(utf8.c_str(),encoded);
    }
    return status==Status::ok ? lend_text(event,encoded,input,Scope::titled_panel) : status;
}

namespace windows_conversation_text {
constexpr u32 title_format=0x18800;
constexpr u32 sidebar_first=0x18820,continue_button=0x18828,sidebar_item_copy=0x18829,
    sidebar_item_width=0x1882A,sidebar_item_index=0x1882B,sidebar_item_index_end=0x1882C;
enum : u32 {trade_enter=0x18830,trade_clear,trade_item,trade_worn,trade_append,trade_join,trade_format,trade_item_copy};
enum : u32 {refusal_clear=0x18838,refusal_singular,refusal_plural,refusal_format};
enum : u32 {target_item_first=0x1883C,target_item_second,target_item_third,target_item_fourth,
    target_append,target_clear,target_debt,target_animal,animal_record,animal_clear,animal_sentence,
    animal_list_clear,retired_animal_list_item,animal_list_append,animal_list_join,animal_list_format,
    animal_options_clear,animal_delivery};
enum : u32 {return_start=0x1884E,return_item_format,return_item_append,return_more_append,return_finish};
enum : u32 {debt_start=0x18853,debt_item_format,debt_item_append,debt_more_append,debt_finish};
enum : u32 {demand_clear=0x18858,demand_format};
constexpr u32 native_list_word_selection=0x1885A;
enum : u32 {robbery_clear=0x1885B,robbery_item,robbery_append,robbery_join,robbery_format};
constexpr u32 reward_action=0x18862;
constexpr u32 gift_item_copy=0x18863,gift_player_sentence=0x18864;
enum : u32 {chat_resource_copy_first=0x18865,chat_resource_copy_second,chat_resource_copy_third};
enum : u32 {greeting_copy_first=0x18868,greeting_copy_second,greeting_copy_third,
    greeting_copy_fourth,greeting_copy_fifth,greeting_speech_first,greeting_speech_second};
enum : u32 {order_item_copy=0x1886F,order_singular_format,order_plural_format,order_option};
enum : u32 {order_confirmation_copy=0x18873,order_confirmation_plural,order_confirmation_singular};
enum : u32 {order_record_name=0x18876,order_request_format,order_request_option};
enum : u32 {order_list_clear=0x18879,order_list_append,order_list_join,order_list_format};
enum : u32 {order_start_record=0x1887D,order_start_format};
constexpr u32 crime_rumor_format=0x1887F;
enum : u32 {sage_direction=0x18880,blacksmith_direction,sage_location_parts,
    blacksmith_location_parts,sage_location_sentence,blacksmith_location_sentence};
constexpr u32 terrain_direction=0x18886;
constexpr u32 crime_rumor_name_copy=0x18887;
constexpr u32 terrain_distance_copy=0x18888,terrain_distance_sentence=0x18889;
constexpr u32 missing_companion_sentence=0x1888A,water_source_sentence=0x1888B;
constexpr u32 gossip_topic_first=0x1888C,gossip_wrapper_first=0x18892,gossip_topic_copy=0x18899;
constexpr u32 companion_debt_clear=0x1889E,companion_debt_sentence=0x1889F;
constexpr u32 delivery_question=0x188A0;
constexpr u32 same_blacksmith_skilled=0x188A1,same_blacksmith_named=0x188A2,same_sage_named=0x188A3;
constexpr u32 order_progress_time=0x188A4,order_ready_time=0x188A5;
constexpr u32 self_introduction=0x188A6;
constexpr u32 smith_skill_quality=0x188A7;
enum : u32 {skill_weapon_first=0x188A8,skill_weapon_same,skill_weapon_different,
            skill_craft_first,skill_craft_same};
constexpr u32 terrain_village_culture=0x188AD;
enum : u32 {person_far=0x188AE,person_prefix,person_visible,person_behind,
            person_corner,person_nearby,person_direction,person_period};
enum : u32 {order_start_duration=0x188B6,order_duration_plural,order_duration_singular};
constexpr u32 companion_activity_sentence=0x188B9;
enum : u32 {companion_remaining_sentence=0x188BA,companion_escort_sentence};
enum : u32 {companion_prepared_sentence=0x188BC,companion_agreed_sentence,companion_leaving_sentence};
constexpr u32 animal_option=0x188BF;
constexpr u32 sidebar_sites[]{0x134842,0x1348A6,0x1348D4,0x134923,
    0x134956,0x1349BB,0x134A65,0x134AAD};
void append_hooks(std::vector<HookSpec>& hooks) {
    if(!windows_build::is_3891()) return;
    hooks.push_back(call(title_format,0x134307,0x10D0,3));
    hooks.push_back(call(smith_skill_quality,0x135A46,0x10D0,4));
    hooks.push_back(call(skill_weapon_first,0x135546,0x10D0,4));
    hooks.push_back(call(skill_weapon_same,0x1355E5,0x10D0,3));
    hooks.push_back(call(skill_weapon_different,0x135615,0x10D0,4));
    hooks.push_back(call(skill_craft_first,0x1359CC,0x10D0,4));
    hooks.push_back(call(skill_craft_same,0x135A29,0x10D0,3));
    hooks.push_back(call(terrain_village_culture,0x13C8BB,0x10D0,3));
    hooks.push_back(call(person_far,0x1399CD,0x10D0,3));
    hooks.push_back(call(person_prefix,0x139A67,0x10D0,3));
    hooks.push_back(call(person_visible,0x139B9B,0x10D0,3));
    hooks.push_back(call(person_behind,0x139BB4,0x10D0,3));
    hooks.push_back(inline_hook(person_corner,0x139A89,{0xB9,0x05,0,0,0}));
    auto nearby=inline_hook(person_nearby,0x139ABA,{0xA1,0,0,0,0});
    const auto nearby_literal=address(at<char>(0x19DDA0));
    std::memcpy(nearby.expected+1,&nearby_literal,4);hooks.push_back(nearby);
    hooks.push_back(inline_hook(person_direction,0x139B48,{0x8B,0xCA,0xC1,0xE9,0x02}));
    auto period=inline_hook(person_period,0x139B6A,{0x66,0xA1,0,0,0,0});
    const auto period_literal=address(at<char>(0x19285C));
    std::memcpy(period.expected+2,&period_literal,4);hooks.push_back(period);
    for(u32 index=0;index<std::size(sidebar_sites);++index)
        hooks.push_back(call(sidebar_first+index,sidebar_sites[index],0x10E5A0,3));
    hooks.push_back(call(continue_button,0x134E89,0x114680,1));
    hooks.push_back(call(sidebar_item_copy,0x134A04,0x10D0,3));
    hooks.push_back(inline_hook(sidebar_item_width,0x134A1C,{0x2B,0xC2,0x83,0xF8,0x1C}));
    hooks.push_back(inline_hook(sidebar_item_index,0x134A23,{0x66,0xC7,0x85,0x12,0xFC,0xFF,0xFF,0x2E,0x2E}));
    auto restore=inline_hook(sidebar_item_index_end,0x134A32,{0xA1,0,0,0,0});
    const auto surface=address(at<void>(0x61BBB10));
    std::memcpy(restore.expected+1,&surface,4);hooks.push_back(restore);
    hooks.push_back(inline_hook(trade_enter,0x137D7E,{0x88,0x85,0xB7,0xF1,0xFF,0xFF}));
    hooks.push_back(call(trade_clear,0x1380F3,0x18AE60,3));
    // Leave the producer call intact: it identifies its native caller by
    // return address. Capture its result after the caller's stack cleanup.
    hooks.push_back(inline_hook(trade_item_copy,0x13812B,{0x8B,0xF2,0x0F,0x1F,0x00}));
    auto worn=inline_hook(trade_worn,0x13819A,{0xA1,0,0,0,0});
    const auto worn_text=address(at<void>(0x1B271C));
    std::memcpy(worn.expected+1,&worn_text,4);hooks.push_back(worn);
    hooks.push_back(inline_hook(trade_append,0x1381BB,{0x8D,0x8D,0xF8,0xF7,0xFF,0xFF}));
    hooks.push_back(call(trade_join,0x138375,0x1627A0,0));
    hooks.push_back(call(trade_format,0x138387,0x10D0,3));
    hooks.push_back(call(refusal_clear,0x1373A7,0x18AE60,3));
    hooks.push_back(call(refusal_singular,0x1373E2,0x10D0,2));
    hooks.push_back(call(refusal_plural,0x13741A,0x10D0,2));
    hooks.push_back(call(refusal_format,0x137D43,0x10D0,3));
    const auto target=address(at<void>(0xA2205E0));
    constexpr u32 target_sites[]{0x13DF09,0x13EA37,0x13EA59,0x13FC55};
    for(u32 i=0;i<std::size(target_sites);++i) {
        auto copy=inline_hook(target_item_first+i,target_sites[i],{0xBA,0,0,0,0});
        std::memcpy(copy.expected+1,&target,4);hooks.push_back(copy);
    }
    auto append=inline_hook(target_append,0x13DF4A,{0xA1,0,0,0,0});
    const auto etc=address(at<void>(0x1B4668));
    std::memcpy(append.expected+1,&etc,4);hooks.push_back(append);
    hooks.push_back(call(target_clear,0x13DE5B,0x18AE60,3));
    auto debt=inline_hook(target_debt,0x13D9AE,{0x0F,0x11,0x05,0,0,0,0});
    std::memcpy(debt.expected+3,&target,4);hooks.push_back(debt);
    auto animal=inline_hook(target_animal,0x13EE0A,{0x8D,0xB0,0,0,0,0});
    const auto animal_records=address(at<void>(0xA2138B0));
    std::memcpy(animal.expected+2,&animal_records,4);hooks.push_back(animal);
    hooks.push_back(inline_hook(animal_record,0x1430BC,{0x8D,0x8D,0x10,0xF8,0xFF,0xFF}));
    hooks.push_back(call(animal_clear,0x142D6F,0x18AE60,3));
    hooks.push_back(call(animal_sentence,0x13EE38,0x10D0,3));
    hooks.push_back(call(animal_list_clear,0x14238E,0x18AE60,3));
    // 5423DA loops to 5423D5: keep that whole string scan at its native address.
    // Observe the returned option index before the caller's argument cleanup.
    hooks.push_back(call(animal_option,0x1423CB,0x134C70,1));
    auto comma=inline_hook(animal_list_append,0x14240C,{0x66,0xA1,0,0,0,0});
    const auto separator=address(at<void>(0x19149C));
    std::memcpy(comma.expected+2,&separator,4);hooks.push_back(comma);
    hooks.push_back(call(animal_list_join,0x14243C,0x1627A0,0));
    hooks.push_back(call(animal_list_format,0x14244E,0x10D0,3));
    auto options=inline_hook(animal_options_clear,0x134B61,{0xBE,0,0,0,0});
    const auto option_records=address(at<void>(0xA21289C));
    std::memcpy(options.expected+1,&option_records,4);hooks.push_back(options);
    hooks.push_back(call(animal_delivery,0x136D99,0x10D0,3));
    hooks.push_back(call(return_start,0x138925,0x162300,0));
    hooks.push_back(call(return_item_format,0x138950,0x10D0,3));
    hooks.push_back(call(return_item_append,0x138A31,0x162300,0));
    hooks.push_back(call(return_more_append,0x138A64,0x162300,0));
    hooks.push_back(inline_hook(return_finish,0x138ACB,{0x8D,0x95,0xF8,0xFB,0xFF,0xFF}));
    hooks.push_back(call(debt_start,0x133F3E,0x162300,0));
    hooks.push_back(call(debt_item_format,0x133FAA,0x10D0,3));
    hooks.push_back(call(debt_item_append,0x133FE1,0x162300,0));
    hooks.push_back(call(debt_more_append,0x134021,0x162300,0));
    hooks.push_back(inline_hook(debt_finish,0x134063,{0x8D,0x95,0xF8,0xFB,0xFF,0xFF}));
    hooks.push_back(call(demand_clear,0x133E5B,0x18AE60,3));
    hooks.push_back(call(demand_format,0x133EC6,0x10D0,3));
    hooks.push_back(inline_hook(native_list_word_selection,0x161FD8,{0x69,0xC3,0x82,0,0,0}));
    hooks.push_back(call(robbery_clear,0x1C66A,0x18AE60,3));
    hooks.push_back(inline_hook(robbery_item,0x1C8CF,{0x8B,0xF2,0x8A,0x02,0x42}));
    auto robbery_separator=inline_hook(robbery_append,0x1C90A,{0x66,0xA1,0,0,0,0});
    std::memcpy(robbery_separator.expected+2,&separator,4);hooks.push_back(robbery_separator);
    hooks.push_back(call(robbery_join,0x13E358,0x1627A0,0));
    hooks.push_back(call(robbery_format,0x13E36A,0x10D0,3));
    hooks.push_back(call(reward_action,0x1395BE,0x10D0,3));
    hooks.push_back(call(delivery_question,0x13B22B,0x10D0,3));
    hooks.push_back(inline_hook(gift_item_copy,0x13B79E,{0x8D,0x95,0xF8,0xFB,0xFF,0xFF}));
    hooks.push_back(call(gift_player_sentence,0x13B86D,0x10D0,3));
    hooks.push_back(inline_hook(chat_resource_copy_first,0x13BD53,{0x8D,0x95,0xF8,0xFB,0xFF,0xFF}));
    hooks.push_back(inline_hook(chat_resource_copy_second,0x13D301,{0x8D,0x95,0xF8,0xF7,0xFF,0xFF}));
    hooks.push_back(inline_hook(chat_resource_copy_third,0x13E89C,{0x8D,0x95,0xF8,0xF7,0xFF,0xFF}));
    hooks.push_back(call(greeting_copy_first,0x140F2C,0x161480,0));
    hooks.push_back(inline_hook(greeting_copy_second,0x140F64,{0x8B,0xD6,0x2B,0xD0,0x0F,0x1F,0x84,0x00,0,0,0,0}));
    hooks.push_back(inline_hook(greeting_copy_third,0x140F97,{0x8B,0xD6,0x2B,0xD0,0x0F,0x1F,0x44,0x00,0}));
    hooks.push_back(inline_hook(greeting_copy_fourth,0x141018,{0x8B,0xC8,0x8B,0xD6,0x2B,0xD1}));
    hooks.push_back(call(greeting_copy_fifth,0x141038,0x161480,0));
    hooks.push_back(inline_hook(greeting_speech_first,0x26F49,{0x8D,0x95,0xF8,0xFB,0xFF,0xFF}));
    hooks.push_back(inline_hook(greeting_speech_second,0x26FC2,{0x8D,0xB5,0xF8,0xFB,0xFF,0xFF}));
    hooks.push_back(inline_hook(order_item_copy,0x1414EA,{0x8D,0x95,0x98,0xFD,0xFF,0xFF}));
    hooks.push_back(call(order_singular_format,0x141512,0x10D0,3));
    hooks.push_back(call(order_plural_format,0x141545,0x10D0,3));
    hooks.push_back(call(order_option,0x141558,0x134C70,1));
    hooks.push_back(inline_hook(order_confirmation_copy,0x13CD72,{0x8D,0x55,0x90,0x83,0xC4,0x04}));
    hooks.push_back(call(order_confirmation_plural,0x13CDAC,0x10D0,3));
    hooks.push_back(call(order_confirmation_singular,0x13CE20,0x10D0,3));
    hooks.push_back(inline_hook(order_record_name,0x13D16D,{0x83,0xBB,0x7C,0x01,0,0,0x01}));
    hooks.push_back(call(order_request_format,0x13D225,0x10D0,3));
    hooks.push_back(call(order_request_option,0x13D254,0x134C70,1));
    hooks.push_back(call(order_list_clear,0x13D10B,0x18AE60,3));
    hooks.push_back(inline_hook(order_list_append,0x13D1CA,{0x8B,0xCA,0xC1,0xE9,0x02}));
    hooks.push_back(call(order_list_join,0x13D27A,0x1627A0,0));
    hooks.push_back(call(order_list_format,0x13D28C,0x10D0,3));
    auto start_record=inline_hook(order_start_record,0x13D05D,{0x83,0xBE,0,0,0,0,0x01});
    const auto order_quantity=address(at<void>(0xA21AC38));
    std::memcpy(start_record.expected+2,&order_quantity,4);hooks.push_back(start_record);
    hooks.push_back(call(order_start_format,0x13D090,0x10D0,4));
    // Keep 561B00's real return address: its resource observer uses it to
    // identify the native producer. Capture EAX at the following copy setup.
    hooks.push_back(inline_hook(order_start_duration,0x13D041,{0x8D,0x55,0x90,0x2B,0xD0}));
    hooks.push_back(call(order_duration_plural,0x13CDF1,0x10D0,3));
    hooks.push_back(call(order_duration_singular,0x13CE65,0x10D0,3));
    // 5417CE consumes the actual activity selected by 55EDD0.
    hooks.push_back(call(companion_activity_sentence,0x1417CE,0x10D0,3));
    // 540D35/540D87 consume the selected TIMESPAN_DAY resource directly.
    hooks.push_back(call(companion_remaining_sentence,0x140D35,0x10D0,4));
    hooks.push_back(call(companion_escort_sentence,0x140D87,0x10D0,3));
    hooks.push_back(call(companion_prepared_sentence,0x135FCD,0x10D0,3));
    hooks.push_back(call(companion_agreed_sentence,0x13C04F,0x10D0,3));
    hooks.push_back(call(companion_leaving_sentence,0x140C94,0x10D0,3));
    hooks.push_back(call(crime_rumor_format,0x1408B1,0x10D0,3));
    hooks.push_back(call(sage_direction,0x13C3D9,0x10D0,3));
    hooks.push_back(call(blacksmith_direction,0x13C67F,0x10D0,4));
    hooks.push_back(call(sage_location_parts,0x13C44C,0x10D0,4));
    hooks.push_back(call(blacksmith_location_parts,0x13C6EF,0x10D0,4));
    hooks.push_back(call(sage_location_sentence,0x13C45E,0x10D0,3));
    hooks.push_back(call(blacksmith_location_sentence,0x13C701,0x10D0,3));
    hooks.push_back(call(same_blacksmith_skilled,0x13C56E,0x10D0,4));
    hooks.push_back(call(same_blacksmith_named,0x13C584,0x10D0,3));
    hooks.push_back(call(same_sage_named,0x13C2EC,0x10D0,3));
    hooks.push_back(call(order_progress_time,0x13E7EF,0x10D0,3));
    hooks.push_back(call(order_ready_time,0x13E836,0x10D0,3));
    hooks.push_back(call(self_introduction,0x139854,0x10D0,4));
    hooks.push_back(call(terrain_direction,0x13C849,0x10D0,5));
    hooks.push_back(inline_hook(crime_rumor_name_copy,0x1407CD,
        {0x8D,0x95,0x28,0xFF,0xFF,0xFF,0x2B,0xD0}));
    hooks.push_back(inline_hook(terrain_distance_copy,0x15EDA6,
        {0x8B,0xD7,0x83,0xC4,0x0C,0x2B,0xD0}));
    hooks.push_back(call(terrain_distance_sentence,0x13C874,0x10D0,3));
    hooks.push_back(call(missing_companion_sentence,0x13BF72,0x10D0,3));
    hooks.push_back(call(water_source_sentence,0x13C1E7,0x10D0,3));
    constexpr u32 gossip_topics[]{0x13A041,0x13A092,0x13A0C4,0x13A0F6,0x13A12C,0x13A162};
    for(u32 i=0;i<std::size(gossip_topics);++i)
        hooks.push_back(call(gossip_topic_first+i,gossip_topics[i],0x10D0,4));
    constexpr u32 gossip_wrappers[]{0x13A1CA,0x13A1F5,0x13A21A,0x13A23F,0x13A264,0x13A289,0x13A2AE};
    for(u32 i=0;i<std::size(gossip_wrappers);++i)
        hooks.push_back(call(gossip_wrapper_first+i,gossip_wrappers[i],0x10D0,3));
    hooks.push_back(inline_hook(gossip_topic_copy,0x13A05B,{0x8D,0x95,0x98,0xFD,0xFF,0xFF}));
    hooks.push_back(call(companion_debt_clear,0x13BF05,0xAABA0,0));
    hooks.push_back(call(companion_debt_sentence,0xAAC78,0x10D0,3));
}
bool joined_animal_name(MessageText& source,std::string& item,const std::string& input,
                        MessageText* enclosing,bool& terminal_tied) {
    if(source.kind==native_message_source::Kind::format &&
       (source.children[0].original==" (%s leash)" || source.children[0].original==" (tied to %s)" ||
        (source.children[0].key=="npc" && source.children[0].original=="%s the %s")))
        enclosing=&source;
    if(source.key=="trade-item-animal-bytes.native") {
        const auto& name=source.syntax.front();
        const auto comma=name.rfind(',');
        const auto native_start=input.rfind(name);
        const auto start=item.rfind(source.original);
        if(comma!=std::string::npos && comma+1<name.size() && native_start!=std::string::npos &&
           start!=std::string::npos &&
           native_start+comma==input.rfind(',',input.rfind(',')-1)) {
            const auto left=name.substr(0,comma),right=name.substr(comma+2);
            const auto previous=source.original;
            source=native_message_source::concat({
                native_message_source::original(message_source_utf8(left.c_str())),
                message_source_lookup("list"," and "),
                native_message_source::original(message_source_utf8(right.c_str()))});
            item.replace(start,previous.size(),source.original);
            return true;
        }
        if(comma!=std::string::npos && comma+1==name.size() && native_start!=std::string::npos &&
           start!=std::string::npos && start+source.original.size()==item.size() &&
           input[native_start+name.size()]==',' &&
           native_start+comma==input.rfind(',',input.rfind(',')-1)) {
            const auto left=name.substr(0,comma),previous=source.original;
            source=native_message_source::concat({
                native_message_source::original(message_source_utf8(left.c_str())),
                message_source_lookup("list"," and ")});
            item.replace(start,previous.size(),source.original);
            terminal_tied=true;
            return true;
        }
        if(comma!=std::string::npos && comma+1==name.size() && native_start!=std::string::npos &&
           start!=std::string::npos && enclosing &&
           native_start+comma==input.rfind(',',input.rfind(',')-1)) {
            const bool tied=enclosing->children[0].original==" (tied to %s)";
            const bool described=enclosing->children[0].original=="%s the %s";
            const char skipped=tied ? ')' : ' ';
            if(input[native_start+name.size()]==skipped && item[start+source.original.size()]==skipped) {
                const auto left=name.substr(0,comma),previous=source.original;
                source=native_message_source::concat({
                    native_message_source::original(message_source_utf8(left.c_str())),
                    message_source_lookup("list"," and ")});
                enclosing->children[0]=message_source_lookup(described ? "npc" : "item",
                    described ? "%sthe %s" : tied ? " (tied to %s" : " (%sleash)");
                item.replace(start,previous.size()+1,source.original);
                terminal_tied=tied;
                return true;
            }
        }
    }
    for(auto child=source.children.rbegin();child!=source.children.rend();++child)
        if(joined_animal_name(*child,item,input,enclosing,terminal_tied)) return true;
    return false;
}
bool bind_selected_comma(MessageText&,std::size_t,const std::string&);
bool bind_formatted_actor(MessageText& source,std::string& item,const std::string& actual) {
    if(source.key=="trade-item-animal-bytes.native") {
        auto native=source.syntax.front();
        const auto first=native.find("%%");
        if(first!=std::string::npos) {
            for(auto position=first;position!=std::string::npos;position=native.find("%%",position+1))
                native.erase(position,1);
            const auto name=message_source_utf8(native.c_str());
            const auto position=item.rfind(source.original);
            if(position!=std::string::npos) {
                auto expected=item;
                expected.replace(position,source.original.size(),name);
                if(expected==actual) {
                    source.original=name;
                    source.syntax.front()=std::move(native);
                    item=actual;
                    return true;
                }
            }
        }
    }
    for(auto child=source.children.rbegin();child!=source.children.rend();++child)
        if(bind_formatted_actor(*child,item,actual)) return true;
    return false;
}
bool joined_item_comma(MessageText& source,const std::string& input) {
    const auto last=input.rfind(',');
    const auto comma=input.rfind(',',last-1);
    if(comma==std::string::npos || comma+1>=input.size() || input[comma+1]!=' ') return false;
    const auto decoded=message_source_utf8(input.c_str());
    const auto prefix=input.substr(0,comma);
    const auto selected=message_source_utf8(prefix.c_str()).size();
    if(decoded.size()<source.original.size()+2 || decoded.compare(decoded.size()-2,2,", ")!=0)
        return false;
    const auto start=decoded.size()-source.original.size()-2;
    if(decoded.compare(start,source.original.size(),source.original)!=0 ||
       selected<start || selected>=start+source.original.size()) return false;
    const auto position=selected-start;
    if(source.original.compare(position,2,", ")!=0) return false;
    auto updated=source.original;
    updated.replace(position,2," and ");
    if(!bind_selected_comma(source,position," and ")) return false;
    source.original=std::move(updated);
    return true;
}
MessageText joined_source(const char* input,const char* original) {
    if(std::strlen(input)>1000) return message_source_lookup("list",original);
    std::vector<MessageText> parts,joined;
    windows_message_values::collect_list_parts(message_source_bound(input),parts);
    bool terminal_tied=false;
    const bool item_comma=!parts.empty() && joined_item_comma(parts.back(),input);
    const bool animal_comma=!parts.empty() && joined_animal_name(parts.back(),parts.back().original,input,nullptr,terminal_tied);
    for(std::size_t i=0;i<parts.size();++i) {
        if(i) joined.push_back(message_source_lookup("list",i+1==parts.size() && !item_comma && !animal_comma ? " and ":", "));
        joined.push_back(parts[i]);
    }
    auto result=native_message_source::concat(std::move(joined));
    if(terminal_tied && result.original.back()==' ') result.original.pop_back();
    const auto actual=message_source_utf8(original);
    if(result.original!=actual) result=native_message_source::unavailable(actual);
    return result;
}
bool joined_word_animal_name(MessageText& source,std::string& item,const std::string& word) {
    if(source.key=="trade-item-animal-bytes.native") {
        const auto& name=source.syntax.front();
        auto comma=name.rfind(", ");
        while(comma!=std::string::npos) {
            const auto previous=name.rfind(' ',comma);
            const auto token=name.substr(previous==std::string::npos ? 0 : previous+1,
                comma-(previous==std::string::npos ? 0 : previous+1)+1);
            const auto start=item.rfind(source.original);
            const auto after_name=start==std::string::npos ? std::string::npos : start+source.original.size();
            const bool second_space=comma+2<name.size() ? name[comma+2]==' ' :
                after_name<item.size() && item[after_name]==' ';
            // 562300 retains the first of consecutive spaces in the word;
            // 561E90 therefore cannot select the preceding comma.
            if(!second_space && start!=std::string::npos && word.size()>=token.size() &&
               word.compare(word.size()-token.size(),token.size(),token)==0) {
                const auto left=name.substr(0,comma),right=name.substr(comma+2),before=source.original;
                source=native_message_source::concat({
                    native_message_source::original(message_source_utf8(left.c_str())),
                    message_source_lookup("list"," and "),
                    native_message_source::original(message_source_utf8(right.c_str()))});
                item.replace(start,before.size(),source.original);
                return true;
            }
            comma=comma==0 ? std::string::npos : name.rfind(", ",comma-1);
        }
        const auto last_comma=name.rfind(',');
        const auto start=item.rfind(source.original);
        if(last_comma!=std::string::npos && last_comma+1==name.size() &&
           start!=std::string::npos && item[start+source.original.size()]==' ' &&
           (start+source.original.size()+1>=item.size() || item[start+source.original.size()+1]!=' ')) {
            const auto previous=name.rfind(' ',last_comma);
            const auto token=name.substr(previous==std::string::npos ? 0 : previous+1);
            if(word.size()>=token.size() && word.compare(word.size()-token.size(),token.size(),token)==0) {
                const auto left=name.substr(0,last_comma),before=source.original;
                source=native_message_source::concat({
                    native_message_source::original(message_source_utf8(left.c_str())),
                    message_source_lookup("list"," and ")});
                item.replace(start,before.size()+1,source.original);
                return true;
            }
        }
    }
    for(auto child=source.children.rbegin();child!=source.children.rend();++child)
        if(joined_word_animal_name(*child,item,word)) return true;
    return false;
}
// 562100 leaves its construction records in place after producing the
// sentence. Count only the bytes that its actual records contribute; these
// are sentence offsets, not display lines or layout coordinates.
std::size_t native_word_output_offset(u32 end) {
    std::size_t offset=0;
    for(u32 i=0;i<end;++i) {
        const auto* word=at<const char>(0xA225318+i*0x82);
        if(*word!='<') {
            offset+=std::strlen(word);
            const auto* next=at<const char>(0xA225318+(i+1)*0x82);
            if(*next && *next!='.') ++offset;
        }
    }
    return offset;
}
bool bind_selected_comma(MessageText& source,std::size_t offset,const std::string& actual) {
    using native_message_source::Kind;
    if(source.key=="trade-item-lowercase.native") {
        const auto& input=source.syntax[0];
        const auto& output=source.syntax[1];
        if(message_source_utf8(input.c_str())!=source.children.front().original ||
           message_source_utf8(output.c_str())!=source.original) return false;
        for(auto comma=output.find(',');comma!=std::string::npos;comma=output.find(',',comma+1)) {
            const auto output_prefix=output.substr(0,comma);
            if(message_source_utf8(output_prefix.c_str()).size()==offset && input[comma]==',') {
                const auto input_prefix=input.substr(0,comma);
                return bind_selected_comma(source.children.front(),
                    message_source_utf8(input_prefix.c_str()).size(),actual);
            }
        }
        return false;
    }
    if(source.kind==Kind::lookup && source.key=="list" && source.original==", " && offset==0) {
        source=native_message_source::concat({message_source_lookup("list"," and ")});
        source.original=actual;
        return true;
    }
    if(source.kind==Kind::concat) {
        std::string original;
        for(const auto& child:source.children) original+=child.original;
        if(original!=source.original) return false;
        std::size_t begin=0;
        for(auto& child:source.children) {
            const auto end=begin+child.original.size();
            if(begin<=offset && offset<end) return bind_selected_comma(child,offset-begin,actual);
            begin=end;
        }
    } else if(source.kind==Kind::format) {
        std::vector<MessageText> arguments(source.children.begin()+1,source.children.end());
        if(native_message_source::format(source.children.front(),arguments,source.syntax).original!=source.original)
            return false;
        const auto& pattern=source.children.front().original;
        std::size_t cursor=0,begin=0;
        for(std::size_t i=0;i<source.syntax.size();++i) {
            const auto position=pattern.find(source.syntax[i],cursor);
            auto literal=pattern.substr(cursor,position-cursor);
            for(auto percent=literal.find("%%");percent!=std::string::npos;percent=literal.find("%%",percent+1))
                literal.erase(percent,1);
            begin+=literal.size();
            auto& child=source.children[i+1];
            const auto end=begin+child.original.size();
            if(begin<=offset && offset<end) return bind_selected_comma(child,offset-begin,actual);
            begin=end;cursor=position+source.syntax[i].size();
        }
    }
    return false;
}
bool bind_word_animal_name(MessageText& source,std::string& item,const std::string& actual,
                           std::size_t selected,bool hidden,const std::string& selected_word,
                           bool& inner_comma) {
    if(source.key=="trade-item-animal-bytes.native" &&
       source.syntax.front().find_first_of("<>")!=std::string::npos) {
        const auto position=item.rfind(source.original);
        if(position!=std::string::npos) {
            const auto before=item.substr(0,position);
            const auto after=item.substr(position+source.original.size());
            if(actual.size()>=before.size()+after.size() &&
               actual.compare(0,before.size(),before)==0 &&
               actual.compare(actual.size()-after.size(),after.size(),after)==0) {
                const auto length=actual.size()-before.size()-after.size();
                const auto name=actual.substr(before.size(),length);
                const bool within=selected>=before.size() && selected<=before.size()+length;
                if(within && !hidden && selected+4<=before.size()+length &&
                   actual.compare(selected,4," and")==0) {
                    const auto position=selected-before.size();
                    auto conjunction=native_message_source::concat({message_source_lookup("list"," and ")});
                    conjunction.original=" and";
                    source=native_message_source::concat({
                        native_message_source::original(name.substr(0,position)),
                        std::move(conjunction),
                        native_message_source::original(name.substr(position+4))});
                    inner_comma=true;
                } else {
                    if(within && hidden && source.syntax.front().find(selected_word)!=std::string::npos)
                        inner_comma=true;
                    source.original=name;
                }
                item=actual;
                return true;
            }
        }
    }
    for(auto child=source.children.rbegin();child!=source.children.rend();++child)
        if(bind_word_animal_name(*child,item,actual,selected,hidden,selected_word,inner_comma)) return true;
    return false;
}
bool bind_word_animals(MessageText& list,const char* output) {
    const std::string native(output);
    const auto count=*at<u32>(0xA225314);
    bool inner_comma=false;
    for(std::size_t i=0;i<list.children.size();++i) {
        auto& item=list.children[i];
        if(item.key!="trade-native-word-range") continue;
        const auto first=static_cast<u32>(item.bits>>32),last=static_cast<u32>(item.bits);
        // 562100 stops when it reaches the game's empty end record.
        if(last>=count) continue;
        const auto begin=native_word_output_offset(first),end=native_word_output_offset(last);
        auto actual=native.substr(begin,end-begin);
        if(i+1<list.children.size()) {
            const auto selected=list.key=="trade-native-word-selection" && list.bits==last-1;
            const std::string separator=selected ? " and " : ", ";
            if(actual.size()<separator.size() ||
               actual.compare(actual.size()-separator.size(),separator.size(),separator)!=0) continue;
            actual.resize(actual.size()-separator.size());
        }
        std::size_t selected=std::string::npos;
        bool hidden=false;
        std::string selected_word;
        if(i+1==list.children.size() && list.key=="trade-native-word-selection" &&
           first<=list.bits && list.bits<last-1) {
            const auto index=static_cast<u32>(list.bits);
            const auto* word=at<const char>(0xA225318+index*0x82);
            auto position=native_word_output_offset(index);
            hidden=*word=='<';
            if(!hidden) position+=std::strlen(word)-4;
            selected=message_source_utf8(native.substr(begin,position-begin).c_str()).size();
            selected_word=list.syntax.front();
        }
        const auto decoded=message_source_utf8(actual.c_str());
        if(selected!=std::string::npos && !hidden && decoded.compare(selected,4," and")==0 &&
           item.original.find(", ",selected)==selected) {
            const auto conjunction=decoded.compare(selected,5," and ")==0 ? " and " : " and";
            auto expected=item.original;
            expected.replace(selected,2,conjunction);
            if(expected==decoded && bind_selected_comma(item,selected,conjunction)) {
                item.original=decoded;inner_comma=true;
            }
        }
        if(!inner_comma)
            bind_word_animal_name(item,item.original,decoded,selected,hidden,selected_word,inner_comma);
    }
    return inner_comma;
}
MessageText list_sentence(const std::vector<MessageText>& items,bool debt,bool inner_comma) {
    if(debt && items.empty()) return message_source_lookup("conversation.form","You've got.");
    // 534021 / 538A64 contribute the authored truncation marker.
    const auto& last=items.back();
    const bool truncated=last.key=="conversation.form" && last.original=="so on";
    const auto count=items.size()-truncated;
    if(count==0) return message_source_lookup("conversation.form",debt ?
        "You've got so on." : "You want to return our so on.");

    std::vector<MessageText> list;
    for(std::size_t i=0;i<count;++i) {
        if(i) list.push_back(message_source_lookup("list",!inner_comma && !truncated && i+1==count ? " and " : ", "));
        list.push_back(items[i]);
    }
    const auto* format=debt ?
        (truncated ? "You've got {0} and so on." : "You've got {0}.") :
        (truncated ? "You want to return our {0} and so on." : "You want to return our {0}.");
    return native_message_source::format(message_source_lookup("conversation.form.t.l",format),
        {native_message_source::concat(std::move(list))},{"{0}"});
}
Status dispatch(const NativeEvent& event,DispatchResult&,bool& handled) {
    handled=event.id==title_format || event.id==animal_option || event.id==smith_skill_quality || (event.id>=companion_activity_sentence && event.id<=companion_leaving_sentence) || (event.id>=skill_weapon_first && event.id<=skill_craft_same) || event.id==terrain_village_culture || (event.id>=person_far && event.id<=person_period) || event.id==reward_action || event.id==delivery_question || event.id==same_blacksmith_skilled || event.id==same_blacksmith_named || event.id==same_sage_named || event.id==order_progress_time || event.id==order_ready_time || event.id==self_introduction || event.id==gift_item_copy || event.id==gift_player_sentence || event.id==crime_rumor_format || event.id==crime_rumor_name_copy || event.id==terrain_direction || event.id==terrain_distance_copy || event.id==terrain_distance_sentence || event.id==missing_companion_sentence || event.id==water_source_sentence || event.id==companion_debt_clear || event.id==companion_debt_sentence ||
        (event.id>=chat_resource_copy_first && event.id<=chat_resource_copy_third) || (event.id>=sidebar_first && event.id<=sidebar_item_index_end) ||
        (event.id>=greeting_copy_first && event.id<=greeting_speech_second) ||
        (event.id>=order_item_copy && event.id<=order_option) ||
        (event.id>=order_confirmation_copy && event.id<=order_confirmation_singular) ||
        (event.id>=order_record_name && event.id<=order_request_option) ||
        (event.id>=order_list_clear && event.id<=order_list_format) ||
        (event.id>=order_start_record && event.id<=order_start_format) ||
        (event.id>=order_start_duration && event.id<=order_duration_singular) ||
        (event.id>=sage_direction && event.id<=blacksmith_location_sentence) ||
        (event.id>=gossip_topic_first && event.id<=gossip_topic_copy) ||
        event.id==native_list_word_selection ||
        (event.id>=trade_enter && event.id<=trade_item_copy) ||
        (event.id>=refusal_clear && event.id<=refusal_format) ||
        (event.id>=target_item_first && event.id<=animal_delivery && event.id!=retired_animal_list_item) ||
        (event.id>=return_start && event.id<=return_finish) ||
        (event.id>=debt_start && event.id<=debt_finish) ||
        (event.id>=demand_clear && event.id<=demand_format) ||
        (event.id>=robbery_clear && event.id<=robbery_format);
    if(!handled) return Status::ok;
    if(event.id==companion_activity_sentence ||
       (event.id>=companion_prepared_sentence && event.id<=companion_leaving_sentence)) {
        if(event.phase==NativePhase::after) {
            const auto* pattern=event.id==companion_activity_sentence ?
                "So, we talked about me {0}... Right?" :
                event.id==companion_prepared_sentence ?
                "Well, I think I have everything I need to start {0} now!" :
                event.id==companion_agreed_sentence ?
                "That's fine with me. I can come {0}. Just be prepared to reward my days of service afterwards." :
                "Now it's time for me to go back home. I won't be {0} any longer.";
            auto sentence=native_message_source::format(
                message_source_lookup("conversation.form.t.t",pattern),
                {message_source_lookup("conversation.form",ptr<const char>(event.arguments[2]))},{"{0}"});
            sentence.key="companion-activity.native";
            message_bind_source(ptr<const char>(event.arguments[0]),std::move(sentence));
        }
        return Status::ok;
    }
    if(event.id==companion_remaining_sentence || event.id==companion_escort_sentence) {
        if(event.phase==NativePhase::after) {
            auto sentence=event.id==companion_remaining_sentence ? native_message_source::format(
                message_source_lookup("conversation.form.t.th",
                    "I will be {0} {1} more. Then it's time for me to go back home."),
                {message_source_lookup("conversation.form",ptr<const char>(event.arguments[2])),
                 message_source_bound(ptr<const char>(event.arguments[3]))},{"{0}","{1}"}) :
                native_message_source::format(message_source_lookup("conversation.form.t.h",
                    "If we don't get where I wanted within {0} I think I have to continue on my own."),
                {message_source_bound(ptr<const char>(event.arguments[2]))},{"{0}"});
            sentence.key="companion-duration.native";
            message_bind_source(ptr<const char>(event.arguments[0]),std::move(sentence));
        }
        return Status::ok;
    }
    if(event.id>=person_far && event.id<=person_behind) {
        if(event.phase==NativePhase::after) {
            auto pronoun=message_source_lookup("conversation.form",ptr<const char>(event.arguments[2]));
            MessageText sentence;
            if(event.id==person_prefix) {
                const auto* format=ptr<const char>(event.arguments[1]);
                const auto* pattern=std::strcmp(format,"A while ago %s was inside ")==0 ?
                    "A while ago {0} was inside {1}." :
                    "At least a moment ago {0} was wandering around here {1}.";
                sentence=native_message_source::format(message_source_lookup("conversation.form.t.tg",pattern),
                    {std::move(pronoun),native_message_source::original("")},{"{0}","{1}"});
            } else {
                const auto* pattern=event.id==person_far ? "I think {0} is around here, but I don't know where exactly." :
                    event.id==person_visible ? "{0} is right over there, you see." :
                    "{0} is right over there, behind your back.";
                sentence=native_message_source::format(message_source_lookup("conversation.form.t.t",pattern),
                    {std::move(pronoun)},{"{0}"});
            }
            sentence.key="person-location.native";
            message_bind_source(ptr<const char>(event.arguments[0]),std::move(sentence));
        }
        return Status::ok;
    }
    if(event.id>=person_corner && event.id<=person_period) {
        if(event.phase==NativePhase::inline_before) {
            auto* destination=ptr<char>(event.frame->ebp-0x428);
            auto sentence=message_source_bound(destination);
            const auto* suffix=event.id==person_corner ? at<char>(0x1B3004) :
                event.id==person_nearby ? at<char>(0x19DDA0) :
                event.id==person_direction ? ptr<char>(event.frame->esi) : at<char>(0x19285C);
            if(event.id==person_corner)
                sentence.children[2]=message_source_lookup("conversation.form",suffix);
            else if(event.id==person_nearby)
                sentence.children[2]=message_source_lookup("geography.format",suffix);
            else if(event.id==person_direction)
                sentence.children[2]=native_message_source::concat({std::move(sentence.children[2]),message_source_bound(suffix)});
            const std::string expected=std::string(destination)+suffix;
            message_bind_copy(destination,expected.c_str(),std::move(sentence));
        }
        return Status::ok;
    }
    if(event.id==terrain_village_culture) {
        if(event.phase==NativePhase::after) {
            auto sentence=native_message_source::format(
                message_source_lookup("conversation.form.t.k","It is {0} village."),
                {message_source_lookup("culture.native",ptr<const char>(event.arguments[2]))},{"{0}"});
            sentence.key="terrain-village-culture.native";
            message_bind_source(ptr<const char>(event.arguments[0]),std::move(sentence));
        }
        return Status::ok;
    }
    if(event.id==smith_skill_quality && event.arguments[1]==address(at<char>(0x1B1F84))) {
        if(event.phase==NativePhase::after) {
            auto sentence=native_message_source::format(
                message_source_lookup("conversation.form.t.tt",
                    "I'm {0} in what I do, and my goods are of {1} quality."),
                {message_source_lookup("conversation.form",ptr<const char>(event.arguments[2])),
                 message_source_lookup("item.quality",ptr<const char>(event.arguments[3]))},
                {"{0}","{1}"});
            sentence.key="village-skill-sentence.native";
            message_bind_source(ptr<const char>(event.arguments[0]),std::move(sentence));
        }
        return Status::ok;
    }
    if(event.id==smith_skill_quality || (event.id>=skill_weapon_first && event.id<=skill_craft_same)) {
        if(event.phase==NativePhase::after) {
            const bool single=event.id==skill_weapon_same || event.id==skill_craft_same;
            const auto* skill_input=ptr<const char>(event.arguments[single?2:3]);
            const auto skill_original=message_source_utf8(skill_input);
            MessageText skill;
            if(!windows_conversation_sources::parse(skill_original,'j',skill))
                skill=native_message_source::unavailable(skill_original);
            MessageText sentence;
            if(single) {
                sentence=native_message_source::format(
                    message_source_lookup("conversation.form.t.j","and {0}."),
                    {std::move(skill)},{"{0}"});
            } else {
                const auto* pattern=event.id==skill_weapon_first ? "I'm {0} with {1}" :
                    event.id==skill_craft_first ? "I'm {0} in {1} " : "and {0} with {1}.";
                sentence.kind=native_message_source::Kind::format;
                sentence.children.push_back(message_source_lookup("conversation.form.t.tj",pattern));
                sentence.syntax={"{1}","{0}"};
                sentence.children.push_back(std::move(skill));
                sentence.children.push_back(message_source_lookup("conversation.form",ptr<const char>(event.arguments[2])));
            }
            sentence.key="village-skill-sentence.native";
            message_bind_source(ptr<const char>(event.arguments[0]),std::move(sentence));
        }
        return Status::ok;
    }
    if(event.id==self_introduction) {
        if(event.phase==NativePhase::after) {
            const auto pattern=std::string(ptr<const char>(event.arguments[2]))+" {0}.";
            auto sentence=native_message_source::format(
                message_source_lookup("conversation.form.t.n",pattern.c_str()),
                {message_source_identity(ptr<const char>(event.arguments[3]))},{"{0}"});
            sentence.key="self-introduction.native";
            message_bind_source(ptr<const char>(event.arguments[0]),std::move(sentence));
        }
        return Status::ok;
    }
    if(event.id==order_progress_time || event.id==order_ready_time) {
        if(event.phase==NativePhase::after) {
            const auto* destination=ptr<const char>(event.arguments[0]);
            const auto* original_time=ptr<const char>(event.arguments[2]);
            auto time=message_source_bound(original_time);
            auto sentence=native_message_source::format(
                message_source_lookup("conversation.form.t.h",event.id==order_progress_time ?
                    "I'm working on it. Come ask again {0}." : "It will be ready {0}."),
                {std::move(time)},{"{0}"});
            sentence.key="smith-order-time.native";
            message_bind_source(destination,std::move(sentence));
        }
        return Status::ok;
    }
    if(event.id==companion_debt_clear) {
        if(event.phase==NativePhase::before)
            windows_messages::values.erase(address(at<char>(0xA222850)));
        return Status::ok;
    }
    if(event.id==companion_debt_sentence) {
        if(event.phase==NativePhase::after) {
            auto sentence=native_message_source::format(
                message_source_lookup("conversation.form.t.c",
                    "I don't think you'll find a companion here until our {0} gets payed."),
                {message_source_bound(ptr<const char>(event.arguments[2]))},{"{0}"});
            sentence.key="companion-debt.native";
            message_bind_source(ptr<const char>(event.arguments[0]),std::move(sentence));
        }
        return Status::ok;
    }
    if(event.id>=gossip_topic_first && event.id<gossip_wrapper_first) {
        if(event.phase==NativePhase::before) {
            windows_messages::values.erase(event.arguments[0]);
            return Status::ok;
        }
        if(event.phase==NativePhase::after) {
            constexpr const char* forms[]{"our {0} needs help with {1}","our {0} has been {1}",
                "we're living {0} now, our {1} can explain","{0}. {1} can tell you",
                "{0} just keeps talking about {1}","{0} wants to have a word with you, about {1}"};
            const auto index=event.id-gossip_topic_first;
            const bool topic_first=index==2 || index==3;
            MessageText topic;
            if(!windows_conversation_sources::parse(message_source_utf8(
                ptr<const char>(event.arguments[topic_first?2:3])),'t',topic)) return Status::ok;
            auto actor=message_source_bound(ptr<const char>(event.arguments[topic_first?3:2]));
            auto sentence=topic_first ? native_message_source::format(
                message_source_lookup("conversation.form.t.tc",forms[index]),
                {std::move(topic),std::move(actor)},{"{0}","{1}"}) :
                native_message_source::format(message_source_lookup("conversation.form.t.ct",forms[index]),
                {std::move(actor),std::move(topic)},{"{0}","{1}"});
            sentence.key="village-gossip-topic.native";
            message_bind_source(ptr<const char>(event.arguments[0]),std::move(sentence));
        }
        return Status::ok;
    }
    if(event.id==gossip_topic_copy) {
        const auto* original=ptr<const char>(event.frame->esi);
        windows_messages::values.erase(event.frame->ebp-0x268);
        MessageText topic;
        if(windows_conversation_sources::parse(message_source_utf8(original),'t',topic)) {
            auto selected=native_message_source::concat({std::move(topic)});
            selected.key="village-gossip-topic.native";
            message_bind_copy(ptr<char>(event.frame->ebp-0x268),original,std::move(selected));
        }
        return Status::ok;
    }
    if(event.id>=gossip_wrapper_first && event.id<gossip_topic_copy) {
        if(event.phase==NativePhase::before) {
            windows_messages::values.erase(event.arguments[0]);
            return Status::ok;
        }
        if(event.phase==NativePhase::after) {
            constexpr const char* forms[]{"But {0}.","Oh, and {0}.","Otherwise, {0}.",
                "But it's more interesting that {0}.","Actually, {0}.",
                "Mmm. And if it matters to you, {0}.","And as usual lately, {0}."};
            const auto* original=ptr<const char>(event.arguments[2]);
            const auto found=windows_messages::values.find(event.arguments[2]);
            if(found==windows_messages::values.end() || found->second.source!=original ||
               found->second.text.key!="village-gossip-topic.native") return Status::ok;
            auto sentence=native_message_source::format(
                message_source_lookup("conversation.form.t.t",forms[event.id-gossip_wrapper_first]),
                {found->second.text},{"{0}"});
            sentence.key="village-gossip.native";
            message_bind_source(ptr<const char>(event.arguments[0]),std::move(sentence));
        }
        return Status::ok;
    }
    if(event.id==water_source_sentence) {
        if(event.phase==NativePhase::after) {
            auto sentence=native_message_source::format(
                message_source_lookup("conversation.form.t.g","Our water supply is {0}."),
                {message_source_bound(ptr<const char>(event.arguments[2]))},{"{0}"});
            sentence.key="water-source.native";
            message_bind_source(ptr<const char>(event.arguments[0]),std::move(sentence));
        }
        return Status::ok;
    }
    if(event.id==missing_companion_sentence) {
        if(event.phase==NativePhase::after) {
            auto sentence=native_message_source::format(
                message_source_lookup("conversation.form.t.c",
                    "No. Not until we see {0} who left with you again."),
                {message_source_bound(ptr<const char>(event.arguments[2]))},{"{0}"});
            sentence.key="missing-companion.native";
            message_bind_source(ptr<const char>(event.arguments[0]),std::move(sentence));
        }
        return Status::ok;
    }
    if(event.id==terrain_distance_copy) {
        const auto* source=ptr<const char>(event.frame->eax);
        message_bind_copy(ptr<char>(event.frame->edi),source,message_source_bound(source));
        return Status::ok;
    }
    if(event.id==terrain_distance_sentence) {
        if(event.phase==NativePhase::after) {
            auto sentence=native_message_source::format(
                message_source_lookup("conversation.form.t.g","It is {0}."),
                {message_source_bound(ptr<const char>(event.arguments[2]))},{"{0}"});
            sentence.key="terrain-distance.native";
            message_bind_source(ptr<const char>(event.arguments[0]),std::move(sentence));
        }
        return Status::ok;
    }
    if(event.id==crime_rumor_name_copy) {
        const auto* source=ptr<const char>(event.frame->eax);
        message_bind_copy(ptr<char>(event.frame->ebp-0xD8),source,message_source_bound(source));
        return Status::ok;
    }
    if(event.id==terrain_direction) {
        if(event.phase==NativePhase::after) {
            auto terrain=message_source_lookup("terrain",ptr<const char>(event.arguments[2]));
            auto direction=message_source_lookup("geography.direction",ptr<const char>(event.arguments[3]));
            auto place=message_source_bound(ptr<const char>(event.arguments[4]));
            MessageText sentence;
            sentence.kind=native_message_source::Kind::format;
            sentence.children.push_back(message_source_lookup("conversation.form.t.ggg",
                "There is a {0} in the {1} {2}."));
            sentence.syntax={"{1}","{2}","{0}"};
            sentence.children.push_back(std::move(direction));
            sentence.children.push_back(std::move(place));
            sentence.children.push_back(std::move(terrain));
            sentence.key="terrain-direction.native";
            message_bind_source(ptr<const char>(event.arguments[0]),std::move(sentence));
        }
        return Status::ok;
    }
    if(event.id==same_blacksmith_skilled || event.id==same_blacksmith_named || event.id==same_sage_named) {
        if(event.phase==NativePhase::after) {
            auto sentence=event.id==same_blacksmith_skilled ? native_message_source::format(
                message_source_lookup("conversation.form.t.tn",
                    "Yes. We are proud to have {0} {1} as our blacksmith."),
                {message_source_lookup("conversation.form",ptr<const char>(event.arguments[2])),
                 message_source_identity(ptr<const char>(event.arguments[3]))},{"{0}","{1}"}) :
                native_message_source::format(message_source_lookup("conversation.form.t.n",
                    "Yes. We have our {0}."),
                {message_source_identity(ptr<const char>(event.arguments[2]))},{"{0}"});
            sentence.key="same-village-named.native";
            message_bind_source(ptr<const char>(event.arguments[0]),std::move(sentence));
        }
        return Status::ok;
    }
    if(event.id>=sage_direction && event.id<=blacksmith_location_sentence) {
        if(event.phase!=NativePhase::after) return Status::ok;
        auto* destination=ptr<const char>(event.arguments[0]);
        if(event.id==sage_direction || event.id==blacksmith_direction) {
            const bool blacksmith=event.id==blacksmith_direction;
            MessageText skill;
            if(blacksmith)
                skill=message_source_lookup("conversation.form",ptr<const char>(event.arguments[2]));
            auto direction=message_source_bound(ptr<const char>(event.arguments[blacksmith?3:2]));
            auto sentence=blacksmith ? native_message_source::format(
                message_source_lookup("conversation.form.t.tg",
                    "Not here, but you can find a {0} blacksmith in a village {1}."),
                {std::move(skill),std::move(direction)},{"{0}","{1}"}) :
                native_message_source::format(message_source_lookup("conversation.form.t.g",
                    "But {0} there is a village with a sage."),{std::move(direction)},{"{0}"});
            sentence.key="village-location-sentence.native";
            message_bind_source(destination,std::move(sentence));
        } else if(event.id==sage_location_parts || event.id==blacksmith_location_parts) {
            auto region=message_source_bound(ptr<const char>(event.arguments[2]));
            auto place=message_source_bound(ptr<const char>(event.arguments[3]));
            auto location=native_message_source::format(
                message_source_lookup("conversation.lexical.geography.format","{0} {1}"),
                {std::move(region),std::move(place)},{"{0}","{1}"});
            location.key="village-location-parts.native";
            message_bind_source(destination,std::move(location));
        } else {
            const auto* location=ptr<const char>(event.arguments[2]);
            const auto found=windows_messages::values.find(event.arguments[2]);
            if(found==windows_messages::values.end() || found->second.source!=location ||
               found->second.text.key!="village-location-parts.native") return Status::ok;
            auto sentence=native_message_source::format(
                message_source_lookup("conversation.form.t.g","It's {0}."),
                {found->second.text},{"{0}"});
            sentence.key="village-location-sentence.native";
            message_bind_source(destination,std::move(sentence));
        }
        return Status::ok;
    }
    if(event.id==crime_rumor_format) {
        if(event.phase==NativePhase::after) {
            const std::string pattern(ptr<const char>(event.arguments[1]));
            constexpr const char* selected[]{
                "Our neighbours came to warn us about %s.",
                "We've been warned about %s at this area.",
                "Unpleasant news about %s have reached us.",
                "We have received many news about %s.",
                "Disturbing rumor about %s has been spreading around here lately.",
                "Many unpleasant rumors about %s have come to our attention."
            };
            for(const auto* native:selected) if(pattern==native) {
                MessageText subject;
                const auto* native_subject=ptr<const char>(event.arguments[2]);
                // 540632 initializes the discriminator to 0; 54067F/5406AD
                // assign 2/1. The corresponding subject is empty, the native
                // murderer literal, or the bound reputation respectively.
                const auto kind=*ptr<const u32>(event.frame->ebp-0x4C64);
                if(kind==1) subject=message_source_bound(native_subject);
                else if(kind==2) subject=message_source_lookup("conversation.form",native_subject);
                else subject=message_source_identity(native_subject);
                auto form=pattern;
                form.replace(form.find("%s"),2,"{0}");
                auto sentence=native_message_source::format(
                    message_source_lookup("conversation.form.t.t",form.c_str()),
                    {std::move(subject)},{"{0}"});
                sentence.key="crime-rumor.native";
                message_bind_source(ptr<const char>(event.arguments[0]),std::move(sentence));
                break;
            }
        }
        return Status::ok;
    }
    if(event.id==order_start_record) {
        const auto* name=at<const char>(0xA21AABC+event.frame->esi);
        MessageText source;
        const auto status=message_crafted_item_source(reinterpret_cast<const unsigned char*>(name)+0x20,name,source);
        if(status==Status::unavailable) source=native_message_source::unavailable(message_source_utf8(name));
        else if(status!=Status::ok) return status;
        message_bind_source(name,std::move(source));
        return Status::ok;
    }
    if(event.id==order_start_duration) {
        const auto* selected=ptr<const char>(event.frame->eax);
        // 53D041..53D051 immediately copy this selected resource.
        message_bind_copy(ptr<char>(event.frame->ebp-0x70),selected,
            message_source_bound(selected));
        return Status::ok;
    }
    if(event.id==order_duration_plural || event.id==order_duration_singular) {
        if(event.phase==NativePhase::after) {
            auto sentence=native_message_source::format(
                message_source_lookup("conversation.form.t.h",event.id==order_duration_plural ?
                    "It will take me {0} to make them." : "It will take me {0} to make it."),
                {message_source_bound(ptr<const char>(event.arguments[2]))},{"{0}"});
            sentence.key="order-duration.native";
            message_bind_source(ptr<const char>(event.arguments[0]),std::move(sentence));
        }
        return Status::ok;
    }
    if(event.id==order_start_format) {
        if(event.phase==NativePhase::after) {
            auto duration=message_source_bound(ptr<const char>(event.arguments[3]));
            std::string pattern(ptr<const char>(event.arguments[1]));
            auto position=pattern.find("%s");pattern.replace(position,2,"{0}");
            position=pattern.find("%s",position+3);pattern.replace(position,2,"{1}");
            auto sentence=native_message_source::format(
                message_source_lookup("conversation.form.t.ih",pattern.c_str()),
                {message_source_bound(ptr<const char>(event.arguments[2])),std::move(duration)},{"{0}","{1}"});
            sentence.key="order-start.native";
            message_bind_source(ptr<const char>(event.arguments[0]),std::move(sentence));
        }
        return Status::ok;
    }
    if(event.id>=order_list_clear && event.id<=order_list_format) {
        auto* buffer=ptr<char>(event.frame->ebp-0x470);
        if(event.id==order_list_clear && event.phase==NativePhase::after)
            message_bind_source(buffer,native_message_source::concat({}));
        else if(event.id==order_list_append) {
            const auto* item=ptr<const char>(event.frame->esi);
            auto list=message_source_bound(buffer);
            auto part=message_source_bound(item);
            if(list.kind==native_message_source::Kind::concat) list.children.push_back(std::move(part));
            else list=native_message_source::concat({std::move(list),std::move(part)});
            list.children.push_back(native_message_source::original(", "));
            const auto expected=std::string(buffer)+item+", ";
            message_bind_copy(buffer,expected.c_str(),std::move(list));
        } else if(event.id==order_list_join && event.phase==NativePhase::after) {
            const auto* original=ptr<const char>(event.frame->eax);
            message_bind_source(original,joined_source(buffer,original));
        } else if(event.id==order_list_format && event.phase==NativePhase::after) {
            auto sentence=native_message_source::format(
                message_source_lookup("conversation.form.t.l","I can make you {0}."),
                {windows_messages::values.at(event.arguments[2]).text},{"{0}"});
            sentence.key="order-list.native";
            message_bind_source(ptr<const char>(event.arguments[0]),std::move(sentence));
        }
        return Status::ok;
    }
    if(event.id==order_record_name) {
        const auto* name=ptr<const char>(event.frame->ebx);
        MessageText source;
        const auto status=message_crafted_item_source(ptr<const unsigned char>(event.frame->ebx+0x20),name,source);
        if(status==Status::unavailable) source=native_message_source::unavailable(message_source_utf8(name));
        else if(status!=Status::ok) return status;
        message_bind_source(name,std::move(source));
        return Status::ok;
    }
    if(event.id>=order_confirmation_copy && event.id<=order_confirmation_singular) {
        if(event.id==order_confirmation_copy) {
            const auto* item=ptr<const char>(event.frame->eax);
            message_bind_copy(ptr<char>(event.frame->ebp-0x70),item,message_source_bound(item));
        } else if(event.phase==NativePhase::after) {
            auto sentence=native_message_source::format(
                message_source_lookup("conversation.form.t.i","Very well. You shall have {0}."),
                {message_source_bound(ptr<const char>(event.arguments[2]))},{"{0}"});
            sentence.key="order-confirmation.native";
            message_bind_source(ptr<const char>(event.arguments[0]),std::move(sentence));
        }
        return Status::ok;
    }
    if(event.id==order_item_copy) {
        const auto* item=ptr<const char>(event.frame->eax);
        message_bind_copy(ptr<char>(event.frame->ebp-0x268),item,message_source_bound(item));
        return Status::ok;
    }
    if(event.id==order_singular_format || event.id==order_plural_format || event.id==order_request_format) {
        if(event.phase==NativePhase::after) {
            std::string pattern(ptr<const char>(event.arguments[1]));
            pattern.replace(pattern.find("%s"),2,"{0}");
            auto sentence=native_message_source::format(
                message_source_lookup("conversation.form.t.i",pattern.c_str()),
                {message_source_bound(ptr<const char>(event.arguments[2]))},{"{0}"});
            message_bind_source(ptr<const char>(event.arguments[0]),std::move(sentence));
        }
        return Status::ok;
    }
    if(event.id==order_option || event.id==order_request_option) {
        if(event.phase==NativePhase::after) {
            const auto* label=ptr<const char>(event.frame->ebp-(event.id==order_option ? 0x138u : 0x870u));
            auto* option=at<char>(0xA21289C+event.frame->eax*0x19C);
            if(std::strcmp(option+2,label)==0) {
                auto source=native_message_source::concat({
                    native_message_source::original(std::string(option,2)),message_source_bound(label)});
                source.key="craft-order-option.native";
                message_bind_source(option,std::move(source));
            }
        }
        return Status::ok;
    }
    if(event.id>=greeting_copy_first && event.id<=greeting_speech_second) {
        if((event.id==greeting_copy_first || event.id==greeting_copy_fifth) && event.phase!=NativePhase::after)
            return Status::ok;
        const auto* selected=ptr<const char>(event.frame->eax);
        const auto destination=event.id<=greeting_copy_fifth ? event.frame->esi : event.frame->ebp-0x408;
        message_bind_copy(ptr<char>(destination),selected,message_source_bound(selected));
        return Status::ok;
    }
    if(event.id>=chat_resource_copy_first && event.id<=chat_resource_copy_third) {
        const auto* selected=ptr<const char>(event.frame->eax);
        const auto offset=event.id==chat_resource_copy_first ? 0x408u : 0x808u;
        message_bind_copy(ptr<char>(event.frame->ebp-offset),selected,message_source_bound(selected));
        return Status::ok;
    }
    if(event.id==gift_item_copy) {
        const auto* item=ptr<const char>(event.frame->eax);
        message_bind_copy(ptr<char>(event.frame->ebp-0x408),item,message_source_bound(item));
        return Status::ok;
    }
    if(event.id==gift_player_sentence) {
        if(event.phase==NativePhase::after) {
            std::string pattern(ptr<const char>(event.arguments[1]));
            pattern.replace(pattern.find("%s"),2,"{0}");
            auto sentence=native_message_source::format(
                message_source_lookup("conversation.form.t.i",pattern.c_str()),
                {windows_messages::values.at(event.arguments[2]).text},{"{0}"});
            sentence.key="gift-player.native";
            message_bind_source(ptr<const char>(event.arguments[0]),std::move(sentence));
        }
        return Status::ok;
    }
    if(event.id==delivery_question) {
        if(event.phase==NativePhase::after) {
            auto sentence=native_message_source::format(
                message_source_lookup("conversation.form.t.i",
                    "Could it be that the {0} I see over there is for me? If so, would you pick it up and deliver..."),
                {message_source_bound(ptr<const char>(event.arguments[2]))},{"{0}"});
            sentence.key="delivery-question.native";
            message_bind_source(ptr<const char>(event.arguments[0]),std::move(sentence));
        }
        return Status::ok;
    }
    if(event.id==reward_action) {
        if(event.phase==NativePhase::after) {
            auto sentence=native_message_source::format(
                message_source_lookup("conversation.form.t.i","gives you {0}."),
                {message_source_bound(ptr<const char>(event.arguments[2]))},{"{0}"});
            message_bind_source(ptr<const char>(event.arguments[0]),std::move(sentence));
        }
        return Status::ok;
    }
    if(event.id>=robbery_clear && event.id<=robbery_format) {
        auto* buffer=at<char>(0x27CEE8);
        if(event.id==robbery_clear && event.phase==NativePhase::after)
            message_bind_source(buffer,native_message_source::concat({}));
        else if(event.id==robbery_item) {
            const auto* item=ptr<const char>(event.frame->edx);
            auto list=message_source_bound(buffer);
            auto part=message_source_bound(item);
            if(list.kind==native_message_source::Kind::concat) list.children.push_back(std::move(part));
            else list=native_message_source::concat({std::move(list),std::move(part)});
            const auto expected=std::string(buffer)+item;
            message_bind_copy(buffer,expected.c_str(),std::move(list));
        } else if(event.id==robbery_append) {
            auto list=message_source_bound(buffer);
            list.children.push_back(native_message_source::original(", "));
            const auto expected=std::string(buffer)+", ";
            message_bind_copy(buffer,expected.c_str(),std::move(list));
        } else if(event.id==robbery_join && event.phase==NativePhase::after) {
            const auto* original=ptr<const char>(event.frame->eax);
            message_bind_source(original,joined_source(buffer,original));
        } else if(event.id==robbery_format && event.phase==NativePhase::after) {
            auto sentence=native_message_source::format(
                message_source_lookup("conversation.form.t.l","We want your {0}."),
                {windows_messages::values.at(event.arguments[2]).text},{"{0}"});
            sentence.key="robbery-demand.native";
            message_bind_source(ptr<const char>(event.arguments[0]),std::move(sentence));
        }
        return Status::ok;
    }
    if(event.id==native_list_word_selection) {
        const auto caller=*ptr<const u32>(event.frame->ebp+4)-static_cast<u32>(host->image_base);
        if(caller==0x138A9A || caller==0x134032) {
            auto& list=windows_messages::values.at(address(at<char>(0xA225318))).text;
            list.key="trade-native-word-selection";
            list.bits=event.frame->ebx;
            list.syntax={at<char>(0xA225318+event.frame->ebx*0x82)};
        }
        return Status::ok;
    }
    if(event.id>=demand_clear && event.id<=demand_format) {
        if(event.phase==NativePhase::after) {
            if(event.id==demand_clear) windows_messages::values.erase(event.arguments[0]);
            else {
                const auto* original=ptr<const char>(event.arguments[2]);
                auto item=message_source_bound(original);
                auto sentence=native_message_source::format(
                    message_source_lookup("conversation.form.t.t","Give our {0} back! It's not for trade!"),
                    {std::move(item)},{"{0}"});
                sentence.key="trade-demand.native";
                message_bind_source(ptr<const char>(event.arguments[0]),std::move(sentence));
            }
        }
        return Status::ok;
    }
    if(event.id>=return_start && event.id<=debt_finish) {
        // 562300 owns the word records; this association lasts only from
        // its native reset through 562100's completed result.
        auto* words=at<char>(0xA225318);
        if((event.id==return_start || event.id==debt_start) && event.phase==NativePhase::after) {
            message_bind_source(words,native_message_source::concat({}));
        } else if((event.id==return_item_format || event.id==debt_item_format) && event.phase==NativePhase::after) {
            const auto* original=ptr<const char>(event.arguments[2]);
            auto item=message_source_bound(original);
            auto source=native_message_source::concat({std::move(item)});
            message_bind_source(ptr<const char>(event.arguments[0]),std::move(source));
        } else if((event.id==return_item_append || event.id==debt_item_append) &&
                  event.phase==NativePhase::after) {
            auto& entry=windows_messages::values.at(address(words)).text.children.back();
            entry.bits|=*at<u32>(0xA225314);
        } else if((event.id==return_item_append || event.id==return_more_append ||
                   event.id==debt_item_append || event.id==debt_more_append) &&
                  event.phase==NativePhase::before) {
            auto list=windows_messages::values.at(address(words)).text;
            if(event.id==return_item_append || event.id==debt_item_append) {
                auto entry=native_message_source::concat({message_source_bound(ptr<const char>(event.frame->edx)).children[0]});
                entry.key="trade-native-word-range";
                entry.bits=static_cast<u64>(*at<u32>(0xA225314))<<32;
                list.children.push_back(std::move(entry));
            }
            else list.children.push_back(message_source_lookup("conversation.form","so on"));
            message_bind_source(words,std::move(list));
        } else if(event.id==return_finish || event.id==debt_finish) {
            auto list=windows_messages::values.at(address(words)).text;
            const bool debt=event.id==debt_finish;
            const auto* actual=ptr<const char>(event.frame->eax);
            bool inner_comma=bind_word_animals(list,actual);
            if(!inner_comma && list.key=="trade-native-word-selection" && !list.children.empty()) {
                auto& item=list.children.back();
                if(item.key=="trade-native-word-range" && (item.bits>>32)<=list.bits &&
                   list.bits<static_cast<u32>(item.bits))
                    inner_comma=joined_word_animal_name(item,item.original,list.syntax.front());
            }
            auto sentence=list_sentence(list.children,debt,inner_comma);
            const auto native=message_source_utf8(actual);
            if(sentence.original!=native) sentence=message_source_identity(actual);
            // Keep the catalog key on the leaf when tagging a fixed sentence.
            sentence=native_message_source::concat({std::move(sentence)});
            sentence.key=debt ? "trade-debt.native" : "trade-return.native";
            message_bind_copy(ptr<char>(event.frame->ebp-0x408),actual,std::move(sentence));
            windows_messages::values.erase(address(words));
        }
        return Status::ok;
    }
    if(event.id==animal_delivery) {
        if(event.phase==NativePhase::before) {
            windows_messages::values.erase(event.arguments[0]);
        } else {
            const auto* target=ptr<const char>(event.arguments[2]);
            const auto found=windows_messages::values.find(event.arguments[2]);
            if(found!=windows_messages::values.end() && found->second.source==target &&
               found->second.text.key=="trade-target.native") {
                std::string pattern(ptr<const char>(event.arguments[1]));
                pattern.replace(pattern.find("%s"),2,"{0}");
                auto sentence=native_message_source::format(
                    message_source_lookup("conversation.form.t.t",pattern.c_str()),
                    {found->second.text},{"{0}"});
                sentence.key="trade-delivery.native";
                message_bind_source(ptr<const char>(event.arguments[0]),std::move(sentence));
            }
        }
        return Status::ok;
    }
    if(event.id==animal_options_clear) {
        for(u32 i=0;i<10;++i) windows_messages::values.erase(address(at<char>(0xA21289C+i*0x19C)));
        return Status::ok;
    }
    if(event.id==animal_option) {
        if(event.phase==NativePhase::after) {
            auto* buffer=ptr<char>(event.frame->ebp-0x470);
            auto list=message_source_bound(buffer);
            const auto* original=ptr<const char>(event.frame->esi);
            auto animal=message_source_bound(original);
            auto* option=at<char>(0xA21289C+event.frame->eax*0x19C);
            if(std::strcmp(option+2,original)==0) {
                auto source=native_message_source::concat({
                    native_message_source::original(std::string(option,2)),animal});
                source.key="trade-animal-option.native";
                message_bind_source(option,std::move(source));
            }
            if(list.kind==native_message_source::Kind::concat) list.children.push_back(std::move(animal));
            else list=native_message_source::concat({std::move(list),std::move(animal)});
            const auto expected=std::string(buffer)+original;
            message_bind_copy(buffer,expected.c_str(),std::move(list));
        }
        return Status::ok;
    }
    if(event.id>=animal_list_clear && event.id<=animal_list_format) {
        auto* buffer=ptr<char>(event.frame->ebp-0x470);
        if(event.id==animal_list_clear && event.phase==NativePhase::after)
            message_bind_source(buffer,native_message_source::concat({}));
        else if(event.id==animal_list_append) {
            auto list=message_source_bound(buffer);
            auto separator=native_message_source::original(", ");
            if(list.kind==native_message_source::Kind::concat) list.children.push_back(std::move(separator));
            else list=native_message_source::concat({std::move(list),std::move(separator)});
            const auto expected=std::string(buffer)+", ";
            message_bind_copy(buffer,expected.c_str(),std::move(list));
        } else if(event.id==animal_list_join && event.phase==NativePhase::after) {
            const auto* original=ptr<const char>(event.frame->eax);
            message_bind_source(original,joined_source(buffer,original));
        } else if(event.id==animal_list_format && event.phase==NativePhase::after) {
            std::string pattern(ptr<const char>(event.arguments[1]));
            pattern.replace(pattern.find("%s"),2,"{0}");
            auto sentence=native_message_source::format(
                message_source_lookup("conversation.form.t.t",pattern.c_str()),
                {windows_messages::values.at(event.arguments[2]).text},{"{0}"});
            sentence.key="trade-animal-list.native";
            message_bind_source(ptr<const char>(event.arguments[0]),std::move(sentence));
        }
        return Status::ok;
    }
    if(event.id==animal_sentence) {
        if(event.phase==NativePhase::after) {
            const auto* original=ptr<const char>(event.arguments[2]);
            auto animal=message_source_bound(original);
            std::string pattern(ptr<const char>(event.arguments[1]));
            pattern.replace(pattern.find("%s"),2,"{0}");
            auto sentence=native_message_source::format(
                message_source_lookup("conversation.form.t.t",pattern.c_str()),
                {std::move(animal)},{"{0}"});
            sentence.key="trade-animal.native";
            message_bind_source(ptr<const char>(event.arguments[0]),std::move(sentence));
        }
        return Status::ok;
    }
    if(event.id==animal_record) {
        const auto* candidate=ptr<const char>(event.frame->ebp-0x7F0);
        auto* record=at<char>(0xA2138B0+event.frame->esi*100);
        message_bind_copy(record,candidate,message_source_bound(candidate));
        return Status::ok;
    }
    if(event.id==animal_clear) {
        if(event.phase==NativePhase::after)
            for(u32 i=0;i<5;++i) windows_messages::values.erase(address(at<char>(0xA2138B0+i*100)));
        return Status::ok;
    }
    if(event.id>=target_item_first && event.id<=target_animal) {
        auto* target=at<char>(0xA2205E0);
        if(event.id<=target_item_fourth || event.id==target_animal) {
            const auto* original=event.id==target_animal ? at<char>(0xA2138B0+event.frame->eax) :
                ptr<const char>(event.frame->eax);
            auto item=message_source_bound(original);
            auto source=native_message_source::concat({std::move(item)});
            source.key="trade-target.native";
            message_bind_copy(target,original,std::move(source));
        } else if(event.id==target_append) {
            const auto* suffix=at<char>(0x1B4668);
            auto source=native_message_source::concat({message_source_bound(target),
                message_source_lookup("conversation.form",suffix)});
            source.key="trade-target.native";
            const auto expected=std::string(target)+suffix;
            message_bind_copy(target,expected.c_str(),std::move(source));
        } else if(event.id!=target_clear || event.phase==NativePhase::after)
            windows_messages::values.erase(address(target));
        return Status::ok;
    }
    if(event.id>=refusal_clear && event.id<=refusal_format) {
        if(event.phase!=NativePhase::after) return Status::ok;
        if(event.id==refusal_clear) {
            windows_messages::values.erase(event.arguments[0]);
        } else if(event.id==refusal_singular || event.id==refusal_plural) {
            const auto* input=ptr<const char>(event.arguments[1]);
            const auto* output=ptr<const char>(event.arguments[0]);
            auto source=message_source_bound(input);
            // 5373E2/53741A use the actual name as the native format string.
            // Their native %% conversion can also occur within an actor name.
            const auto actual=message_source_utf8(output);
            if(source.original!=actual) bind_formatted_actor(source,source.original,actual);
            if(source.original!=actual) source=native_message_source::unavailable(actual);
            message_bind_source(output,std::move(source));
        } else {
            const auto* argument=ptr<const char>(event.arguments[2]);
            MessageText value;
            auto status=Status::ok;
            if(event.arguments[2]==event.frame->ebp-0x1EC || event.arguments[2]==event.frame->ebp-0x31C) {
                value=windows_messages::values.at(event.arguments[2]).text;
                // 5376DE and 537D2C may uppercase the first native byte.
                value.original=message_source_utf8(argument);
            } else if(event.arguments[2]==event.frame->ebp-0x74) {
                status=windows_conversation_sources::source(argument,value);
            } else value=message_source_bound(argument);
            std::string translated;
            if(status==Status::ok) status=message_project_source(value,true,translated);
            if(status==Status::unavailable) {
                auto sentence=message_source_identity(ptr<const char>(event.arguments[0]));
                sentence.key="trade-refusal.native";
                message_bind_source(ptr<const char>(event.arguments[0]),std::move(sentence));
                return Status::ok;
            }
            if(status!=Status::ok) return status;
            std::string pattern(ptr<const char>(event.arguments[1]));
            pattern.replace(pattern.find("%s"),2,"{0}");
            auto sentence=native_message_source::format(
                message_source_lookup("conversation.form.t.t",pattern.c_str()),{std::move(value)},{"{0}"});
            sentence.key="trade-refusal.native";
            message_bind_source(ptr<const char>(event.arguments[0]),std::move(sentence));
        }
        return Status::ok;
    }
    if(event.id>=trade_enter && event.id<=trade_item_copy) {
        const auto buffer=event.frame->ebp-0x808;
        if(event.id==trade_enter) {
            windows_messages::values.erase(event.frame->ebp-0x408);
            windows_messages::values.erase(buffer);
        } else if(event.id==trade_clear && event.phase==NativePhase::after) {
            message_bind_source(ptr<char>(buffer),native_message_source::concat({}));
        } else if(event.id==trade_item_copy) {
            auto list=message_source_bound(ptr<const char>(buffer));
            const auto* item=ptr<const char>(event.frame->edx);
            auto item_source=message_source_bound(item);
            if(list.kind==native_message_source::Kind::concat) list.children.push_back(std::move(item_source));
            else list=native_message_source::concat({std::move(list),std::move(item_source)});
            const auto expected=std::string(ptr<char>(buffer))+item;
            message_bind_copy(ptr<char>(buffer),expected.c_str(),std::move(list));
        } else if(event.id==trade_worn) {
            auto list=message_source_bound(ptr<const char>(buffer));
            auto worn=message_source_lookup("conversation.form"," (being worn)");
            if(list.kind==native_message_source::Kind::concat) {
                auto item=std::move(list.children.back());
                list.children.back()=native_message_source::concat({std::move(item),std::move(worn)});
            } else list=native_message_source::concat({std::move(list),std::move(worn)});
            const auto expected=std::string(ptr<char>(buffer))+" (being worn)";
            message_bind_copy(ptr<char>(buffer),expected.c_str(),std::move(list));
        } else if(event.id==trade_append) {
            auto list=message_source_bound(ptr<const char>(buffer));
            auto separator=native_message_source::original(", ");
            if(list.kind==native_message_source::Kind::concat) list.children.push_back(std::move(separator));
            else list=native_message_source::concat({std::move(list),std::move(separator)});
            const auto expected=std::string(ptr<char>(buffer))+", ";
            message_bind_copy(ptr<char>(buffer),expected.c_str(),std::move(list));
        } else if(event.id==trade_join && event.phase==NativePhase::after) {
            const auto* original=ptr<const char>(event.frame->eax);
            const auto* input=ptr<const char>(buffer);
            message_bind_source(original,joined_source(input,original));
        } else if(event.id==trade_format && event.phase==NativePhase::after) {
            const auto* destination=ptr<const char>(event.arguments[0]);
            // 538375 has just bound this exact 5627A0 result, including the
            // native empty-list result. The generic bound reader treats an
            // empty input as an absent operand and would discard that source.
            auto list=windows_messages::values.at(event.arguments[2]).text;
            auto sentence=native_message_source::format(
                message_source_lookup("conversation.form.t.l","{0}."),{std::move(list)},{"{0}"});
            sentence.key="trade-suggestion.native";
            message_bind_source(destination,std::move(sentence));
        }
        return Status::ok;
    }
    if(event.id==sidebar_item_copy) {
        if(event.phase!=NativePhase::after) return Status::ok;
        const auto source=windows_messages::values.at(event.arguments[2]).text;
        message_bind_source(ptr<const char>(event.arguments[0]),source);
        if(!chinese_enabled) return Status::ok;
        std::string text;auto status=message_project_source(source,true,text);
        if(status==Status::unavailable)
            text=message_source_utf8(ptr<const char>(event.arguments[0]));
        else if(status!=Status::ok) return status;
        std::vector<char> encoded;status=encode_component_original(text.c_str(),encoded);
        if(status==Status::ok) std::memcpy(ptr<void>(event.arguments[0]),encoded.data(),encoded.size());
        return status;
    }
    if(event.id>=sidebar_item_width) {
        if(!chinese_enabled) return Status::ok;
        if(event.id==sidebar_item_width) {
            render::Metrics measured{};
            const auto status=metrics_at_outline(ptr<const char>(event.frame->ebp-0x408),
                *at<const unsigned char>(0x134A38),measured);
            // Only extend the original strlen operand. Its own SUB/CMP/JB
            // still decides whether this native item label is abbreviated.
            event.frame->eax=event.frame->edx+(measured.logical_width+7)/8;
            return status;
        }
        if(event.id==sidebar_item_index) {
            const auto* text=ptr<const char>(event.frame->ebp-0x408);
            const auto retained=*at<const std::int32_t>(0x134A26)+0x408;
            std::size_t cut=0;
            for(std::size_t next=0;text[next];) {
                next+=static_cast<unsigned char>(text[next])<0x80?1u:2u;
                const std::string prefix(text,next);render::Metrics measured{};
                const auto status=metrics_at_outline(prefix.c_str(),*at<const unsigned char>(0x134A38),measured);
                if(status!=Status::ok) return status;
                if(measured.logical_width>retained*8) break;
                cut=next;
            }
            // Convert the native retained-character index to a complete
            // encoded-glyph byte index. The two ORIGINAL MOVs write both
            // dots and NUL; their original branch remains the only caller.
            // EAX is dead after the native length comparison until 134A32.
            event.frame->eax=event.frame->ebp;
            event.frame->ebp+=static_cast<u32>(cut-retained);
        } else if((event.frame->eflags&1u)==0) {
            // The original JB and its two MOVs preserve the CMP carry flag.
            // Only the non-JB branch used the converted native write index.
            event.frame->ebp=event.frame->eax;
        }
        return Status::ok;
    }
    if(event.id>=sidebar_first && event.id<=continue_button) {
        if(event.phase==NativePhase::after) {end(event.token);return Status::ok;}
        const auto scope=event.id==continue_button?Scope::plain_button:Scope::text;
        const auto outline=event.id==continue_button?0:event.arguments[2];
        begin(event,scope,outline);
        if(event.id==sidebar_first+6) {
            // 134A04 has already projected the item and 134A23 has applied
            // the native abbreviation. Consume that exact scratch text.
            return Status::ok;
        }
        if(event.id==sidebar_first+3 && chinese_enabled) {
            const auto* original=ptr<const char>(event.arguments[0]);
            const auto found=windows_messages::values.find(event.arguments[0]);
            if(found!=windows_messages::values.end() && found->second.source==original &&
               found->second.text.key=="trade-target.native") {
                std::string text;auto status=message_project_source(found->second.text,true,text);
                if(status==Status::unavailable) text=message_source_utf8(original);
                else if(status!=Status::ok) return status;
                std::vector<char> encoded;status=encode_component_original(text.c_str(),encoded);
                return status==Status::ok ? lend_text(event,encoded,event.arguments[0],scope,outline) : status;
            }
        }
        return lend_conversation_display(event,event.arguments[0],scope,outline);
    }
    if(event.phase!=NativePhase::after) return Status::ok;
    // The real sprintf and original stack buffer have finished unchanged.
    // Its sole operand is the immediately preceding 1342F8 -> AD4F0 result.
    message_bind_source(ptr<const char>(event.arguments[0]),native_message_source::format(
        message_source_lookup("conversation.format",ptr<const char>(event.arguments[1])),
        {windows_messages::values.at(event.arguments[2]).text},{"%s"}));
    return Status::ok;
}
}
