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
    const auto status=native_text_resource::resolve_source(source,resolve_display_text,encode_component_original,encoded);
    if(status==Status::unavailable) {
        // Translation failure retains this native title, including any UTF-8
        // name, through the original native title lifecycle.
        return native_conversation_language::unicode_title(event,input);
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
    animal_list_clear,animal_list_item,animal_list_append,animal_list_join,animal_list_format,
    animal_options_clear,animal_delivery};
enum : u32 {return_start=0x1884E,return_item_format,return_item_append,return_more_append,return_finish};
enum : u32 {debt_start=0x18853,debt_item_format,debt_item_append,debt_more_append,debt_finish};
enum : u32 {demand_clear=0x18858,demand_format};
constexpr u32 sidebar_sites[]{0x134842,0x1348A6,0x1348D4,0x134923,
    0x134956,0x1349BB,0x134A65,0x134AAD};
void append_hooks(std::vector<HookSpec>& hooks) {
    if(!windows_build::is_3891()) return;
    hooks.push_back(call(title_format,0x134307,0x10D0,3));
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
    hooks.push_back(inline_hook(animal_list_item,0x1423D3,{0x8B,0xD6,0x8A,0x02,0x42}));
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
}
MessageText joined_source(const char* input,const char* original) {
    if(std::strlen(input)>1000) return message_source_lookup("list",original);
    std::vector<MessageText> parts,joined;
    windows_message_values::collect_list_parts(message_source_bound(input),parts);
    for(std::size_t i=0;i<parts.size();++i) {
        if(i) joined.push_back(message_source_lookup("list",i+1==parts.size()?" and ":", "));
        joined.push_back(parts[i]);
    }
    auto result=native_message_source::concat(std::move(joined));
    const auto actual=message_source_utf8(original);
    if(result.original!=actual) {
        std::vector<MessageText> prefix;
        std::string native_prefix;
        for(std::size_t i=0;i+1<parts.size();++i) {
            native_prefix+=parts[i].original+", ";
            prefix.push_back(parts[i]);
            prefix.push_back(message_source_lookup("list",", "));
        }
        if(actual.compare(0,native_prefix.size(),native_prefix)==0) {
            prefix.push_back(native_message_source::original(actual.substr(native_prefix.size())));
            result=native_message_source::concat(std::move(prefix));
        } else result=native_message_source::original(actual);
    }
    return result;
}
MessageText list_sentence(const std::vector<MessageText>& items,bool debt) {
    if(debt && items.empty()) return message_source_lookup("conversation.form","You've got.");
    // 534021 / 538A64 contribute the authored truncation marker.
    const auto& last=items.back();
    const bool truncated=last.key=="conversation.form" && last.original=="so on";
    const auto count=items.size()-truncated;
    if(count==0) return message_source_lookup("conversation.form",debt ?
        "You've got so on." : "You want to return our so on.");

    std::vector<MessageText> list;
    for(std::size_t i=0;i<count;++i) {
        if(i) list.push_back(message_source_lookup("list",!truncated && i+1==count ? " and " : ", "));
        list.push_back(items[i]);
    }
    const auto* format=debt ?
        (truncated ? "You've got {0} and so on." : "You've got {0}.") :
        (truncated ? "You want to return our {0} and so on." : "You want to return our {0}.");
    return native_message_source::format(message_source_lookup("conversation.form.t.l",format),
        {native_message_source::concat(std::move(list))},{"{0}"});
}
Status dispatch(const NativeEvent& event,DispatchResult&,bool& handled) {
    handled=event.id==title_format || (event.id>=sidebar_first && event.id<=sidebar_item_index_end) ||
        (event.id>=trade_enter && event.id<=trade_item_copy) ||
        (event.id>=refusal_clear && event.id<=refusal_format) ||
        (event.id>=target_item_first && event.id<=animal_delivery) ||
        (event.id>=return_start && event.id<=return_finish) ||
        (event.id>=debt_start && event.id<=debt_finish) ||
        (event.id>=demand_clear && event.id<=demand_format);
    if(!handled) return Status::ok;
    if(event.id>=demand_clear && event.id<=demand_format) {
        if(event.phase==NativePhase::after) {
            if(event.id==demand_clear) windows_messages::values.erase(event.arguments[0]);
            else {
                const auto* original=ptr<const char>(event.arguments[2]);
                auto item=message_source_bound(original);
                std::string translated;const auto status=message_project_source(item,true,translated);
                if(status==Status::unavailable) item=message_source_identity(original);
                else if(status!=Status::ok) return status;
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
            std::string translated;const auto status=message_project_source(item,true,translated);
            if(status==Status::unavailable) item=message_source_identity(original);
            else if(status!=Status::ok) return status;
            auto source=native_message_source::concat({std::move(item)});
            message_bind_source(ptr<const char>(event.arguments[0]),std::move(source));
        } else if((event.id==return_item_append || event.id==return_more_append ||
                   event.id==debt_item_append || event.id==debt_more_append) &&
                  event.phase==NativePhase::before) {
            auto list=windows_messages::values.at(address(words)).text;
            if(event.id==return_item_append || event.id==debt_item_append)
                list.children.push_back(message_source_bound(ptr<const char>(event.frame->edx)).children[0]);
            else list.children.push_back(message_source_lookup("conversation.form","so on"));
            message_bind_source(words,std::move(list));
        } else if(event.id==return_finish || event.id==debt_finish) {
            auto list=windows_messages::values.at(address(words)).text;
            const bool debt=event.id==debt_finish;
            auto sentence=list_sentence(list.children,debt);
            const auto* actual=ptr<const char>(event.frame->eax);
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
    if(event.id>=animal_list_clear && event.id<=animal_list_format) {
        auto* buffer=ptr<char>(event.frame->ebp-0x470);
        if(event.id==animal_list_clear && event.phase==NativePhase::after)
            message_bind_source(buffer,native_message_source::concat({}));
        else if(event.id==animal_list_item) {
            auto list=message_source_bound(buffer);
            const auto* original=ptr<const char>(event.frame->esi);
            auto animal=message_source_bound(original);
            std::string translated;const auto status=message_project_source(animal,true,translated);
            if(status==Status::unavailable) animal=message_source_identity(original);
            else if(status!=Status::ok) return status;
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
        } else if(event.id==animal_list_append) {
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
            std::string translated;const auto status=message_project_source(animal,true,translated);
            if(status==Status::unavailable) animal=message_source_identity(original);
            else if(status!=Status::ok) return status;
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
            std::string translated;const auto status=message_project_source(item,true,translated);
            if(status==Status::unavailable) item=message_source_identity(original);
            else if(status!=Status::ok) return status;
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
            // Preserve the displayed input when that operation changes it.
            if(source.original!=message_source_utf8(output)) source=message_source_identity(output);
            message_bind_source(output,std::move(source));
        } else {
            const auto* argument=ptr<const char>(event.arguments[2]);
            MessageText value;
            if(event.arguments[2]==event.frame->ebp-0x1EC || event.arguments[2]==event.frame->ebp-0x31C) {
                value=windows_messages::values.at(event.arguments[2]).text;
                // 5376DE and 537D2C may uppercase the first native byte.
                value.original=message_source_utf8(argument);
            } else if(event.arguments[2]==event.frame->ebp-0x74) {
                const auto status=windows_conversation_sources::source(argument,value);
                if(status==Status::unavailable) value=message_source_identity(argument);
                else if(status!=Status::ok) return status;
            } else value=message_source_bound(argument);
            std::string translated;const auto status=message_project_source(value,true,translated);
            if(status==Status::unavailable) value=message_source_identity(argument);
            else if(status!=Status::ok) return status;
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
            std::string translated_item;
            const auto item_status=message_project_source(item_source,true,translated_item);
            if(item_status==Status::unavailable) item_source=message_source_identity(item);
            else if(item_status!=Status::ok) return item_status;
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
            MessageText sentence;
            if(list.kind==native_message_source::Kind::original) {
                sentence=native_message_source::format(native_message_source::original("%s"),
                    {message_source_identity(destination)},{"%s"});
            } else {
                sentence=native_message_source::format(
                    message_source_lookup("conversation.form.t.l","{0}."),{std::move(list)},{"{0}"});
            }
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
