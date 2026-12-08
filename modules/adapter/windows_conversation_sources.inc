namespace windows_message_history {
bool robber_quest_reply(const std::string&,native_message_source::Text&);
bool robber_quest_contact(const std::string&,native_message_source::Text&);
bool robber_quest_region(const std::string&,bool,native_message_source::Text&);
bool robber_quest_activity(const std::string&,native_message_source::Text&);
bool robber_quest_witness(const std::string&,native_message_source::Text&);
}
// Complete native conversation inputs, reconstructed from their statically
// extracted text grammar. This contains no page, position or drawing state.
namespace windows_conversation_sources {
using Text=native_message_source::Text;
struct Form {const char* source;const char* slots;char kind;const char* order;const char* domain;};
struct Lexeme {const char* source;const char* domain;const char* key;char kind;};
const Form forms[]{
#include "windows_conversation_forms.inc"
#include "windows_conversation_speech_forms.inc"
#include "windows_conversation_corpse_forms.inc"
#include "windows_memorial_forms.inc"
};
const Lexeme lexemes[]{
#include "windows_message_bark_lexemes.inc"
#include "windows_conversation_lexemes.inc"
// The same complete utterances reach 425720/4258B0 live and FE2B0 later.
// Resolve their confirmed npc.speech identity before compound-item rules.
#include "windows_message_history_speech_words.inc"
};
const char* append_pieces[]{
#include "windows_conversation_appends.inc"
};
struct Rule {
    std::string source,slots;char kind;std::string order,domain;
    std::vector<std::string> literals;
    std::vector<std::size_t> variables;
};
struct Grammar {
    std::map<std::string,std::vector<const Form*>> literals;
    std::map<std::string,std::vector<const Lexeme*>> words;
    std::vector<Rule> rules;
    Grammar():Grammar(std::begin(forms),std::end(forms),std::begin(lexemes),std::end(lexemes)) {}
    Grammar(const Form* first_form,const Form* last_form,
            const Lexeme* first_word,const Lexeme* last_word) {
        for(auto word=first_word;word!=last_word;++word) words[word->source].push_back(word);
        for(auto entry=first_form;entry!=last_form;++entry) {
            const auto& form=*entry;
            if(!*form.slots) {literals[form.source].push_back(&form);continue;}
            Rule rule{form.source,form.slots,form.kind,form.order,form.domain,{},{}};
            std::size_t start=0;
            for(auto next=rule.source.find('{',start);next!=std::string::npos;next=rule.source.find('{',start)) {
                rule.literals.push_back(rule.source.substr(start,next-start));
                const auto end=rule.source.find('}',next);
                rule.variables.push_back(static_cast<std::size_t>(std::stoul(rule.source.substr(next+1,end-next-1))));
                start=end+1;
            }
            rule.literals.push_back(rule.source.substr(start));
            rules.push_back(std::move(rule));
        }
        // The original complete sentence rules precede their shorter native
        // lexical constructions. Matching never replaces words in a sentence.
        std::stable_sort(rules.begin(),rules.end(),[](const Rule& left,const Rule& right) {
            return left.source.size()-left.slots.size()*3 > right.source.size()-right.slots.size()*3;
        });
    }
};
const Grammar& grammar() {static const Grammar value;return value;}
// 54BA30 inserts a native culture-table entry into either "people" or
// "men". Resolve that exact entry in its sentence-specific word domain.
bool culture_people(const std::string& input,char kind,Text& output) {
    const auto& words=grammar().words;
    const auto word=words.find(input);
    if(word==words.end()) return false;
    for(const auto* lexeme:word->second) {
        if(std::strcmp(lexeme->domain,"culture.native")!=0) continue;
        output=native_message_source::lookup(TextComponent::message_value,lexeme->key,
            kind=='.'?"culture.native.people":"culture.native.men");
        return true;
    }
    return false;
}
bool parse_uncached(const std::string&,char,Text&,bool);
bool parse_impl(const std::string& input,char kind,Text& output,bool quest_tags) {
    windows_text_parse::ParseSession session;
    const auto domain=quest_tags ? windows_text_parse::ParseDomain::quest_conversation :
        windows_text_parse::ParseDomain::live_conversation;
    return session.resolve(domain,input,kind,output,
        [quest_tags](const std::string& value,char value_kind,Text& text) {
            return parse_uncached(value,value_kind,text,quest_tags);
        });
}
bool parse(const std::string& input,char kind,Text& output) {
    return parse_impl(input,kind,output,false);
}
bool accepts(char input,char source) {
    if(input=='t') return true;
    if(input=='C') return source=='c';
    // 48E4F0's persisted memorial location is either a plain generated place
    // or its native terrain/culture prefix followed by that same place.
    if(input=='L') return source=='L' || source=='g';
    if(input=='l') return source=='l' || source=='i' || source=='c';
    if(input=='g') return source=='g' || source=='d' || source=='k';
    return input==source;
}
bool domain(const std::string& input,char kind,Text& output,bool quest_tags=false) {
    if(quest_tags && kind=='p' && input=="<plr_identity>") {
        output=native_message_source::original(input);return true;
    }
    if(kind=='n') {output=native_message_source::original(input);return true;}
    if(kind=='a') {
        if(input!=message_source_utf8(at<char>(0xA32A6E8))) return false;
        output=native_message_source::original(input);return true;
    }
    if(kind=='v') {
        if(input.empty() || input.find_first_not_of("0123456789.+- ")!=std::string::npos) return false;
        output=native_message_source::original(input);return true;
    }
    return parse_impl(input,kind,output,quest_tags);
}
bool item_actor_domain(const std::string& input,char kind,Text& output,bool quest_tags) {
    return domain(input,kind=='c'?'C':kind,output,quest_tags);
}
std::string native_lowercase_actor_bytes(const char* name) {
    std::string lower;
    const auto to_lower=*at<int (__cdecl *)(int)>(0x18C504);
    for(auto* p=reinterpret_cast<const unsigned char*>(name);*p;) {
        const auto bytes=native_name_input::span(p);
        if(bytes) {lower.append(reinterpret_cast<const char*>(p),bytes);p+=bytes;continue;}
        auto value=static_cast<unsigned char>(to_lower(*p++));
        // 4D408E..4D40B5 selects these exact native Nordic substitutions.
        if(value==0x84 || value==0x8e || value==0xc4) value=0xe4;
        else if(value==0x94 || value==0x99 || value==0xd6) value=0xf6;
        lower.push_back(static_cast<char>(value));
    }
    return lower;
}
std::string native_lowercase_actor(const char* name) {
    const auto lower=native_lowercase_actor_bytes(name);
    return message_source_utf8(lower.c_str());
}
template<class Domain>
bool match(const Rule& rule,const std::string& input,std::size_t slot,std::size_t position,
           std::vector<std::string>& operands,std::vector<Text>& values,Domain resolve) {
    const auto& literal=rule.literals[slot];
    if(input.compare(position,literal.size(),literal)!=0) return false;
    position+=literal.size();
    if(slot==rule.variables.size()) {
        if(position!=input.size()) return false;
        values.clear();
        for(std::size_t index=0;index<operands.size();++index) {
            Text value;
            if(!resolve(operands[index],rule.slots[index],value)) return false;
            values.push_back(std::move(value));
        }
        return true;
    }
    const auto& next=rule.literals[slot+1];
    const auto variable=rule.variables[slot];
    const bool repeated=std::find(rule.variables.begin(),rule.variables.begin()+slot,variable)!=rule.variables.begin()+slot;
    // The last operand followed by an empty suffix must consume all remaining
    // input. Shorter endpoints cannot complete this same native production.
    auto end=next.empty()?(slot+1==rule.variables.size()?input.size():position):input.find(next,position);
    while(end!=std::string::npos && end<=input.size()) {
        const auto operand=input.substr(position,end-position);
        if(!repeated) operands[variable]=operand;
        if((!repeated || operands[variable]==operand) && match(rule,input,slot+1,end,operands,values,resolve)) return true;
        if(end==input.size()) break;
        end=next.empty()?end+1:input.find(next,end+1);
    }
    return false;
}
bool parse_uncached(const std::string& input,char kind,Text& output,bool quest_tags) {
    if(input.empty()) {output=native_message_source::original("");return true;}
    if(kind=='.' || kind=='/') return culture_people(input,kind,output);
    // plr_identity's native proper-name branch is precisely this game field.
    if(kind=='p' && input==message_source_utf8(at<char>(0xA32A6E8))) {
        output=native_message_source::original(input);return true;
    }
    if(kind=='p' && input==message_source_utf8(at<char>(0xA32A6F6))) {
        const auto component=static_cast<TextComponent>(static_cast<u32>(TextComponent::profile_culture_0)+
            *at<unsigned char>(0xA32A6F5));
        output=native_message_source::lookup(component,input);return true;
    }
    const auto& data=grammar();
    const auto literal=data.literals.find(input);
    if(literal!=data.literals.end()) {
        for(const auto* form:literal->second) if(accepts(kind,form->kind)) {
            output=native_message_source::lookup(TextComponent::message_value,input,form->domain);return true;
        }
    }
    const auto word=data.words.find(input);
    if(word!=data.words.end()) {
        for(const auto* lexeme:word->second) {
            // These native identifiers can share spellings with other words;
            // retain the producer's specific word domain.
            if(kind=='j' ? std::strcmp(lexeme->domain,"skill")!=0 :
               kind=='O' ? std::strcmp(lexeme->domain,"activity")!=0 :
               kind=='R' ? std::strcmp(lexeme->domain,"treasure")!=0 :
               kind=='H' ? std::strcmp(lexeme->domain,"terrain")!=0 :
               kind=='Q' ? std::strcmp(lexeme->domain,"sound.noun")!=0 : !accepts(kind,lexeme->kind)) continue;
            output=native_message_source::lookup(TextComponent::message_value,lexeme->key,lexeme->domain);return true;
        }
    }
    if(kind=='c' || kind=='C') {
        // AD4F0's proper-name branch reads +30h in the two adjacent native
        // 500-record actor banks (40CF80..40CFA7, 40D318..40D34A).
        // Match actual names in those fields, never arbitrary unknown English.
        for(u32 actor=0;actor<1000;++actor) {
            const auto* name=at<char>(0x5D51430+actor*0x568);
            if(input!=(kind=='C'?native_lowercase_actor(name):message_source_utf8(name))) continue;
            output=native_message_source::original(input);return true;
        }
    }
    for(const auto& rule:data.rules) {
        if(!accepts(kind,rule.kind)) continue;
        std::vector<std::string> operands(rule.slots.size());
        std::vector<Text> values;
        const auto resolve=[kind,quest_tags](const std::string& value,char value_kind,Text& text) {
            return kind=='C' ? item_actor_domain(value,value_kind,text,quest_tags) :
                domain(value,value_kind,text,quest_tags);
        };
        if(!match(rule,input,0,0,operands,values,resolve)) {
            // 53E7EF and 537D43 format these exact complete sentences.
            // An unresolved actual operand must not be consumed as a name
            // by the shorter "I'm {0}." identity rule.
            if(rule.kind=='t' &&
               ((rule.slots=="h" && rule.source=="I'm working on it. Come ask again {0}.") ||
                (rule.slots=="t" && rule.source=="I'm afraid that {0} is too much for me to carry right now.")) &&
               match(rule,input,0,0,operands,values,
                   [](const std::string& value,char,Text& text) {
                       text=native_message_source::original(value);return true;
                   })) {
                output=native_message_source::unavailable(input);
                return true;
            }
            continue;
        }
        // 4527FC and 4529CC persist the same English shape with different
        // container and portion meanings. This grammar has no producer field
        // to choose between them; preserve the complete native display input.
        if(rule.kind=='i' && rule.source=="{0} of {1}" &&
           rule.slots=="ii" && rule.domain=="conversation.lexical.item") {
            output=native_message_source::unavailable(input);
            return true;
        }
        // Original parameter order and Chinese grammatical order are both
        // explicit static metadata. Keep each proper name in its own operand.
        output={};output.kind=native_message_source::Kind::format;output.original=input;
        output.children.push_back(native_message_source::lookup(
            TextComponent::message_value,rule.source,rule.domain));
        for(const auto position:rule.order) {
            const auto index=static_cast<std::size_t>(position-'0');
            output.syntax.push_back("{"+std::to_string(index)+"}");
            output.children.push_back(values[index]);
        }
        return true;
    }
    if(kind=='g') {
        // 4A8F50's named-region branch: the native 96 x 64 region cells
        // select a proper-name record with bit 8000h. These are game data,
        // not UI text snapshots or guesses about unrecognized strings.
        for(u32 region=0;region<96*64;++region) {
            const auto record=*at<std::uint16_t>(0x54F1200+region*2);
            if((record&0x8000)==0) continue;
            if(input!=message_source_utf8(at<char>(0x54F7220+(record&0x7fff)*8))) continue;
            output=native_message_source::original(input);return true;
        }
    }
    if(kind=='t') {
        // These are the exact complete authored fragments concatenated by
        // native dialogue/quest builders, including their original spaces.
        // This is a source grammar operation, never a word substitution pass.
        for(const auto* piece:append_pieces) {
            const std::string atom(piece);
            if(input.size()<=atom.size()) continue;
            Text rest;
            if(input.compare(0,atom.size(),atom)==0 && parse_impl(input.substr(atom.size()),'t',rest,quest_tags)) {
                output=native_message_source::concat({native_message_source::lookup(
                    TextComponent::message_value,atom,"conversation.form"),std::move(rest)});
                return true;
            }
            if(input.compare(input.size()-atom.size(),atom.size(),atom)==0 &&
               parse_impl(input.substr(0,input.size()-atom.size()),'t',rest,quest_tags)) {
                output=native_message_source::concat({std::move(rest),native_message_source::lookup(
                    TextComponent::message_value,atom,"conversation.form")});
                return true;
            }
        }
    }
    return false;
}
bool quest_requested_quantity_unavailable(const std::string& phrase,bool quest_tags) {
    // 549E20/549E44 construct this actual quantity and item phrase.
    const auto separator=phrase.find(" of those ");
    const bool single=phrase.compare(0,4,"one ")==0;
    if(!single && (separator==std::string::npos || separator==0 ||
       phrase.substr(0,separator).find_first_not_of("0123456789")!=std::string::npos)) return false;
    const auto name=single ? phrase.substr(4) : phrase.substr(separator+10);
    Text translated;
    return !parse_impl(name,'i',translated,quest_tags);
}
bool quest_requested_item(const std::string& input,Text& output) {
    // 549B40 writes this exact reply with the selected quantity phrase into
    // the saved quest; 53A520 reads that reply.
    const std::string prefix="I appreciate your kindness, <plr_identity>. So, ";
    const std::string suffix=" is what I'm asking.";
    if(input.size()<prefix.size()+suffix.size() ||
       input.compare(0,prefix.size(),prefix)!=0 ||
       input.compare(input.size()-suffix.size(),suffix.size(),suffix)!=0) return false;
    const auto phrase=input.substr(prefix.size(),input.size()-prefix.size()-suffix.size());
    if(!quest_requested_quantity_unavailable(phrase,true)) return false;
    output=native_message_source::original(input);
    output.key="quest-native-original";
    return true;
}
bool quest_request_intro(const std::string& input,Text& output) {
    // 54A117/54A132 append these two selected native sentences to TALKLINE 0.
    const std::string suffix=", huh?";
    const std::string request="Say, would it be possible for you to give me ";
    for(const auto* category:{"quality arrows","nice knives"}) {
        const auto first=std::string("It appears you've got ")+category+
            " and that's just what I happen to need. ";
        const auto prefix=first+request;
        if(input.size()<prefix.size()+suffix.size() ||
           input.compare(0,prefix.size(),prefix)!=0 ||
           input.compare(input.size()-suffix.size(),suffix.size(),suffix)!=0) continue;
        const auto phrase=input.substr(prefix.size(),input.size()-prefix.size()-suffix.size());
        if(!quest_requested_quantity_unavailable(phrase,false)) return false;
        output=native_message_source::original(input);
        return true;
    }
    return false;
}
bool quest_offered_reward(const std::string& input,Text& output) {
    // 549B40 inserts the already-selected reward into this saved reply.
    const std::string prefix="I need all my gear, <plr_identity>, and if you do also then so be it. ";
    const std::string suffix=" is all I can trade away, if you care.";
    if(input.size()<prefix.size()+suffix.size() ||
       input.compare(0,prefix.size(),prefix)!=0 ||
       input.compare(input.size()-suffix.size(),suffix.size(),suffix)!=0) return false;
    const auto reward=input.substr(prefix.size(),input.size()-prefix.size()-suffix.size());
    Text translated;
    if(parse_impl(reward,'t',translated,true)) return false;
    output=native_message_source::original(input);
    output.key="quest-native-original";
    return true;
}
bool quest_tag_source(const char* original,Text& output) {
    const auto input=message_source_utf8(original);
    return parse_impl(input,'t',output,true) || quest_requested_item(input,output) || quest_offered_reward(input,output);
}
Status source(const char* original,Text& output) {
    const auto input=message_source_utf8(original);
    return parse(input,'t',output) || quest_request_intro(input,output)?Status::ok:Status::unavailable;
}
Status utf8(const char* original,std::string& output) {
    Text text;
    const auto status=source(original,text);
    return status==Status::ok?message_project_source(text,true,output):status;
}
Status bind_line(native_menu_component::Handle menu,u32 row,const char* label) {
    // 542786 copies the actual ChatOption records into the native menu.
    for(u32 i=0;i<10;++i) {
        const auto* option=at<char>(0xA21289C+i*0x19C);
        const auto found=windows_messages::values.find(address(option));
        if(found==windows_messages::values.end() || found->second.source!=option ||
           (found->second.text.key!="trade-animal-option.native" &&
            found->second.text.key!="craft-order-option.native") || std::strcmp(label,option)!=0) continue;
        std::string translated;const auto status=message_project_source(found->second.text,true,translated);
        if(status==Status::unavailable) {
            const auto original=message_source_utf8(label);
            native_menu_model::bind_row(menu,row,native_text_resource::original_text(original.c_str()),{});
        } else if(status==Status::ok)
            native_menu_model::bind_row(menu,row,windows_inventory::expression(option,found->second.text),{});
        return status==Status::unavailable ? Status::ok : status;
    }
    const auto* suffix=std::strchr(label,'.')+1;
    Text text;auto status=source(suffix,text);
    if(status==Status::ok) {
        std::string translated;status=message_project_source(text,true,translated);
    }
    if(status==Status::unavailable) {
        // The actual native row includes its key prefix; keep that complete
        // input when its conversation translation is unavailable.
        const auto original=message_source_utf8(label);
        native_menu_model::bind_row(menu,row,native_text_resource::original_text(original.c_str()),{});
        return Status::ok;
    }
    if(status!=Status::ok) return status;
    native_menu_model::bind_row(menu,row,windows_inventory::expression(suffix,text),std::string(label,suffix));
    return Status::ok;
}
Status bind_menu(native_menu_component::Handle menu) {
    const auto& records=native_menu_model::paint_records(menu);
    u32 count{};std::memcpy(&count,records.header.data()+0x14,sizeof(count));
    for(u32 row=0;row<count;++row) {
        const auto* label=reinterpret_cast<const char*>(records.rows.data()+row*native_menu_model::row_stride);
        if(!*label) continue; // The actual native empty separator rows.
        const auto status=bind_line(menu,row,label);if(status!=Status::ok) return status;
    }
    return Status::ok;
}
}

Status bind_chat_lines_menu(native_menu_component::Handle menu) {
    return windows_conversation_sources::bind_menu(menu);
}
Status bind_chat_line_record(const NativeEvent& event) {
    const auto row=(event.frame->esi-address(at<void>(0x5F4EF10)))/native_menu_model::row_stride;
    return windows_conversation_sources::bind_line(native_menu_component::source(),row,ptr<const char>(event.frame->esi));
}
Status lend_conversation_sentence(const NativeEvent& event) {
    if(!chinese_enabled || !windows_build::is_3891()) return Status::ok;
    std::string utf8;
    const auto* original=ptr<const char>(event.frame->ecx);
    const auto* trade=native_conversation_language::constructing ?
        native_conversation_language::constructing_sentence : conversation_trade_source(event);
    const auto caller=*ptr<const u32>(event.frame->ebp+4);
    const auto caller_rva=caller-static_cast<u32>(host->image_base);
    const char* key=nullptr;
    switch(caller_rva) {
    case 0x13EE4B:key="trade-animal.native";break;
    case 0x142461:key="trade-animal-list.native";break;
    case 0x136DAC:key="trade-delivery.native";break;
    case 0x13B880:key="gift-player.native";break;
    case 0x13B23E:key="delivery-question.native";break;
    case 0x13CDBF:case 0x13CE33:key="order-confirmation.native";break;
    case 0x13CE04:case 0x13CE78:key="order-duration.native";break;
    case 0x13D29F:key="order-list.native";break;
    case 0x13D0A3:key="order-start.native";break;
    case 0x1408C4:key="crime-rumor.native";break;
    case 0x13C382:case 0x13C3EC:case 0x13C620:case 0x13C68F:
        key="village-location-sentence.native";break;
    case 0x13C2FF:case 0x13C597:key="same-village-named.native";break;
    case 0x135559:case 0x135636:case 0x1359DF:case 0x135A59:
        key="village-skill-sentence.native";break;
    case 0x13C85C:key="terrain-direction.native";break;
    case 0x13C887:key="terrain-distance.native";break;
    case 0x13C8CE:key="terrain-village-culture.native";break;
    case 0x13BF85:key="missing-companion.native";break;
    case 0x13BF1C:key="companion-debt.native";break;
    case 0x13C1F6:key="water-source.native";break;
    case 0x13A2C1:key="village-gossip.native";break;
    case 0x139ED9:key="village-weather.native";break;
    case 0x13E850:key="smith-order-time.native";break;
    case 0x139867:key="self-introduction.native";break;
    case 0x13991A:key="person-location.native";break;
    case 0x1417E1:case 0x135FE0:case 0x13C062:case 0x140CDA:
        key="companion-activity.native";break;
    case 0x140D9A:key="companion-duration.native";break;
    case 0x13A818:key="quest-tagged-reply.native";break;
    case 0x13BD08:key="trade-inventory-error.native";break;
    case 0x13BB9C:key="trade-resource.native";break;
    case 0x13E012:case 0x13E144:case 0x140385:case 0x1405DC:
    case 0x13BD7E:case 0x13D328:case 0x13E8BC:
    case 0x13E4E1:case 0x14108A:case 0x1410AC:
    case 0x1408F1:case 0x14092D:case 0x140997:case 0x1409E1:
    case 0x140A2A:case 0x140ABB:case 0x1410EC:case 0x1415B2:
        key="trade-resource.native";break;
    case 0x136D73:case 0x1369A6:case 0x138D37:case 0x138E1B:
    case 0x13DAB6:case 0x13DD26:case 0x13DE30:case 0x13DFF6:
    case 0x14060B:case 0x140AD1:case 0x14130F:case 0x141353:case 0x1413A1:
    // The two consecutive native responses in the trade-ban branch.
    case 0x141702:case 0x141713:
        key="trade-resource.native";break;
    }
    if(!native_conversation_language::constructing && key) {
        const auto found=windows_messages::values.find(event.frame->ecx);
        if(found!=windows_messages::values.end() && found->second.source==original &&
           (found->second.text.key==key ||
            (caller_rva==0x141713 && found->second.text.key=="trade-demand.native") ||
            (caller_rva==0x13BD08 && found->second.text.key=="trade-resource.native")))
            trade=&found->second.text;
    }
    if(!native_conversation_language::constructing && caller_rva==0x14287B) {
        const auto* option=ptr<const char>(event.frame->ecx-2);
        const auto found=windows_messages::values.find(event.frame->ecx-2);
        if(found!=windows_messages::values.end() && found->second.source==option &&
           found->second.text.key=="craft-order-option.native")
            trade=&found->second.text.children[1];
    }
    windows_conversation_sources::Text quest_reply;
    constexpr const char* robber_prefix=
        "I was lost in the woods when I met them and then ran for my life without watching scenery. ";
    constexpr const char* contact_prefix=
        "If you really are up to confronting them you should talk to ";
    constexpr const char* sighting_prefix=
        "I sure did! And I was lucky it didn't end up to be the last time for me to roam in forests of ";
    constexpr const char* robbery_prefix=
        "As soon as they noticed me they grabbed their blades and stepped forward. ";
    constexpr const char* activity_prefix="They move around ";
    constexpr const char* witness_middle=
        " was out in the woods and stumbled into them by accident. He was lucky to get away alive as they didn't hesitate to attack. You really should go talk to ";
    const bool robber_story=std::strncmp(original,robber_prefix,std::strlen(robber_prefix))==0;
    const bool robber_contact=std::strncmp(original,contact_prefix,std::strlen(contact_prefix))==0;
    const bool robber_sighting=std::strncmp(original,sighting_prefix,std::strlen(sighting_prefix))==0;
    const bool robber_robbery=std::strncmp(original,robbery_prefix,std::strlen(robbery_prefix))==0;
    const bool robber_activity=std::strncmp(original,activity_prefix,std::strlen(activity_prefix))==0 &&
        std::strstr(original," and can be lurking anywhere out there now. Sneaky forest robbers!")!=nullptr;
    const bool robber_witness=std::strstr(original,witness_middle)!=nullptr;
    if(!native_conversation_language::constructing && !trade && caller_rva==0x13A818 &&
       (robber_story || robber_contact || robber_sighting || robber_robbery || robber_activity || robber_witness)) {
        const auto input=message_source_utf8(original);
        const bool translated=robber_story ? windows_message_history::robber_quest_reply(input,quest_reply) :
            robber_contact ? windows_message_history::robber_quest_contact(input,quest_reply) :
            robber_activity ? windows_message_history::robber_quest_activity(input,quest_reply) :
            robber_witness ? windows_message_history::robber_quest_witness(input,quest_reply) :
            windows_message_history::robber_quest_region(input,robber_robbery,quest_reply);
        if(!translated)
            quest_reply=native_message_source::original(input);
        trade=&quest_reply;
    }
    auto status=trade ? message_project_source(*trade,true,utf8) :
        windows_conversation_sources::utf8(original,utf8);
    // The original input can contain native single-byte Nordic letters.
    // Lend its decoded text to the same native word flow when translation is
    // unavailable, so the existing scalar boundary handles those letters.
    if(status==Status::unavailable) {
        utf8.clear();
        status=decode_parser_original(original,utf8);
    }
    if(status!=Status::ok) return status;
    // 533A16/5343A6 consume UTF-8 scalars and encode each for native drawing.
    // Keep the loan in UTF-8, including translated sentences' original names.
    std::vector<char> display(utf8.begin(),utf8.end());display.push_back('\0');
    auto loan=event;loan.token=0xFFFFFFF600000000ull|event.frame->ebp;
    return lend_text(loan,display,event.frame->ecx,Scope::allocation);
}
Status lend_conversation_display(const NativeEvent& event,u32& input,Scope scope,u32 outline) {
    if(!chinese_enabled) return Status::ok;
    const auto* original=ptr<const char>(input);
    windows_conversation_sources::Text text;
    auto status=windows_conversation_sources::source(original,text);
    std::vector<char> encoded;
    if(status==Status::ok) {
        const auto source=windows_inventory::expression(original,text);
        status=native_text_resource::resolve_source(source,resolve_display_text,encode_component_original,encoded);
    }
    if(status==Status::unavailable) {
        std::string native;
        status=decode_parser_original(original,native);
        if(status==Status::ok) status=encode_component_original(native.c_str(),encoded);
    }
    return status==Status::ok?lend_text(event,encoded,input,scope,outline):status;
}
Status lend_conversation_reward_emote(const NativeEvent& event,u32& input,u32 outline) {
    if(!chinese_enabled) return Status::ok;
    const auto* original=ptr<const char>(input);
    const auto lend_original=[&] {
        std::string native;
        auto status=decode_parser_original(original,native);
        std::vector<char> encoded;
        if(status==Status::ok) status=encode_component_original(native.c_str(),encoded);
        return status==Status::ok ? lend_text(event,encoded,input,Scope::hud_centered,outline) : status;
    };
    const auto* actor=at<const char>(0x5D51408+*at<u32>(0xA220630)*0x568);
    MessageText subject;
    if(!windows_conversation_sources::parse(message_source_utf8(actor),'c',subject)) return lend_original();
    auto action=message_source_bound(ptr<const char>(event.frame->esi));
    auto sentence=native_message_source::format(
        message_source_lookup("conversation.form.t.ct","{0} {1}"),
        {std::move(subject),std::move(action)},{"{0}","{1}"});
    const auto source=windows_inventory::expression(original,sentence);
    std::vector<char> encoded;
    const auto status=native_text_resource::resolve_source(source,resolve_display_text,encode_component_original,encoded);
    if(status==Status::unavailable) return lend_original();
    return status==Status::ok?lend_text(event,encoded,input,Scope::hud_centered,outline):status;
}
