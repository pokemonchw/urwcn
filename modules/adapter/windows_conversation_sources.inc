// Complete native conversation inputs, reconstructed from their statically
// extracted text grammar. This contains no page, position or drawing state.
namespace windows_conversation_sources {
using Text=native_message_source::Text;
struct Form {const char* source;const char* slots;char kind;const char* order;const char* domain;};
struct Lexeme {const char* source;const char* domain;const char* key;char kind;};
const Form forms[]{
#include "windows_conversation_forms.inc"
#include "windows_conversation_speech_forms.inc"
#include "windows_memorial_forms.inc"
};
const Lexeme lexemes[]{
#include "windows_conversation_lexemes.inc"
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
bool parse(const std::string&,char,Text&);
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
bool domain(const std::string& input,char kind,Text& output) {
    if(kind=='n') {output=native_message_source::original(input);return true;}
    if(kind=='a') {
        if(input!=message_source_utf8(at<char>(0xA32A6E8))) return false;
        output=native_message_source::original(input);return true;
    }
    if(kind=='v') {
        if(input.empty() || input.find_first_not_of("0123456789.+- ")!=std::string::npos) return false;
        output=native_message_source::original(input);return true;
    }
    return parse(input,kind,output);
}
bool item_actor_domain(const std::string& input,char kind,Text& output) {
    return domain(input,kind=='c'?'C':kind,output);
}
std::string native_lowercase_actor(const char* name) {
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
    return message_source_utf8(lower.c_str());
}
using Domain=bool (*)(const std::string&,char,Text&);
bool match(const Rule& rule,const std::string& input,std::size_t slot,std::size_t position,
           std::vector<std::string>& operands,std::vector<Text>& values,Domain resolve=domain) {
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
    auto end=next.empty()?position:input.find(next,position);
    while(end!=std::string::npos && end<=input.size()) {
        const auto operand=input.substr(position,end-position);
        if(!repeated) operands[variable]=operand;
        if((!repeated || operands[variable]==operand) && match(rule,input,slot+1,end,operands,values,resolve)) return true;
        if(end==input.size()) break;
        end=next.empty()?end+1:input.find(next,end+1);
    }
    return false;
}
bool parse(const std::string& input,char kind,Text& output) {
    if(input.empty()) {output=native_message_source::original("");return true;}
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
            if(!accepts(kind,lexeme->kind)) continue;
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
        if(!match(rule,input,0,0,operands,values,kind=='C'?item_actor_domain:domain)) continue;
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
            if(input.compare(0,atom.size(),atom)==0 && parse(input.substr(atom.size()),'t',rest)) {
                output=native_message_source::concat({native_message_source::lookup(
                    TextComponent::message_value,atom,"conversation.form"),std::move(rest)});
                return true;
            }
            if(input.compare(input.size()-atom.size(),atom.size(),atom)==0 &&
               parse(input.substr(0,input.size()-atom.size()),'t',rest)) {
                output=native_message_source::concat({std::move(rest),native_message_source::lookup(
                    TextComponent::message_value,atom,"conversation.form")});
                return true;
            }
        }
    }
    return false;
}
Status source(const char* original,Text& output) {
    return parse(message_source_utf8(original),'t',output)?Status::ok:Status::unavailable;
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
           found->second.text.key!="trade-animal-option.native" || std::strcmp(label,option)!=0) continue;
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
            (caller_rva==0x141713 && found->second.text.key=="trade-demand.native")))
            trade=&found->second.text;
    }
    auto status=trade ? message_project_source(*trade,true,utf8) :
        windows_conversation_sources::utf8(original,utf8);
    // A missing translation leaves the accepted native input in ECX.  The
    // original word flow consumes it and a redraw can finish normally.
    if(status==Status::unavailable) return Status::ok;
    if(status!=Status::ok) return status;
    // Only this read-only native word-flow invocation sees the UTF-8 loan.
    // Its accepted English sentence remains with the existing logical owner.
    std::vector<char> display;status=encode_parser_original(utf8.c_str(),display);
    if(status!=Status::ok) return status;
    auto loan=event;loan.token=0xFFFFFFF600000000ull|event.frame->ebp;
    return lend_text(loan,display,event.frame->ecx,Scope::allocation);
}
Status lend_conversation_display(const NativeEvent& event,u32& input,Scope scope,u32 outline) {
    windows_conversation_sources::Text text;
    auto status=windows_conversation_sources::source(ptr<const char>(input),text);
    if(status!=Status::ok) return status;
    const auto source=windows_inventory::expression(ptr<const char>(input),text);
    if(!chinese_enabled) return Status::ok;
    std::vector<char> encoded;
    status=native_text_resource::resolve_source(source,resolve_display_text,encode_component_original,encoded);
    return status==Status::ok?lend_text(event,encoded,input,scope,outline):status;
}
