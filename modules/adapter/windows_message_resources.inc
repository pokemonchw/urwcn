// Windows 3.89 resource-message semantic companions.
// Evidence: docs/evidence/settlement-text-builders-ghidra.c,
// settlement-message-helpers-ghidra.c, settlement-dynamic-values-ghidra.c,
// settlement-message-builders-disassembly.txt and settlement-chat-disassembly.txt.
// The game alone selects resource branches and expands original English text.
// This observes those same operations. It stores no UI position or layout and
// never calls a native builder again or writes an original game text buffer.
namespace windows_message_values {
void observe_value(u32,u32,const char*,const MessageText&);
}

namespace windows_message_resources {
enum Hook : u32 {
    build_begin=0xb500,initial_lookup,tag_value,hear_lookup,body_lookup,
    hear_format,build_finish,chat_selected,chat_expand,chat_finish,chat_enter,
    lookup_plain_selected,lookup_branch_selected,lookup_debug_selector,
    lookup_diagnostic,lookup_hear_selected,herbal_effect_name,quest_expand
};

enum class LookupOrigin : u32 { key_reference,selected_template,debug_selector,diagnostic };

struct Text {
    u32 owner{};
    std::string key;
    MessageText source;
    std::string query;
    Status status=Status::ok;
    bool present{};
};
struct Build {
    bool active{};
    u32 callsite{};
    Text body;
    Text hear;
    LookupOrigin lookup_origin=LookupOrigin::key_reference;
    bool lookup_hear{};
};
// A native item tag can enter 451770 -> 4AE750 -> 4AECB0 -> 561B00.
// These are synchronous native construction frames, not completed messages.
std::vector<Build> builds;
struct Chat {
    bool active{};
    Text body;
};
std::vector<Chat> chats;

void save_text(std::vector<unsigned char>& state,const Text& text) {
    message_state_write(state,text.owner);
    message_state_string(state,text.key);
    native_message_source::write(state,text.source);
    message_state_string(state,text.query);
    message_state_write(state,text.status);
    message_state_write(state,text.present);
}

void restore_text(const unsigned char*& state,Text& text) {
    message_state_read(state,text.owner);
    message_state_string(state,text.key);
    text.source=native_message_source::read(state);
    message_state_string(state,text.query);
    message_state_read(state,text.status);
    message_state_read(state,text.present);
}

// Native calls can be suspended in a nested message wait while the business
// module is replaced. Preserve only their unfinished semantic companions.
void save(std::vector<unsigned char>& state) {
    message_state_write(state,static_cast<u32>(builds.size()));
    for(const auto& build:builds) {
        message_state_write(state,build.active);
        message_state_write(state,build.callsite);
        save_text(state,build.body);
        save_text(state,build.hear);
        message_state_write(state,build.lookup_origin);
        message_state_write(state,build.lookup_hear);
    }
    message_state_write(state,static_cast<u32>(chats.size()));
    for(const auto& chat:chats) {
        message_state_write(state,chat.active);
        save_text(state,chat.body);
    }
}

void restore(const unsigned char*& state) {
    u32 count{};
    message_state_read(state,count);
    builds.resize(count);
    for(auto& build:builds) {
        message_state_read(state,build.active);
        message_state_read(state,build.callsite);
        restore_text(state,build.body);
        restore_text(state,build.hear);
        message_state_read(state,build.lookup_origin);
        message_state_read(state,build.lookup_hear);
    }
    message_state_read(state,count);
    chats.resize(count);
    for(auto& chat:chats) {
        message_state_read(state,chat.active);
        restore_text(state,chat.body);
    }
}

void append_hooks(std::vector<HookSpec>& hooks) {
    using native_name_input::instruction;
    using native_name_input::native_call;
    hooks.push_back(native_call(build_begin,0x161b9b,0x161330,0));
    hooks.push_back(native_call(initial_lookup,0x161ba7,0x160cb0,0));
    hooks.push_back(native_call(tag_value,0x1613d4,0x1601c0,0));
    hooks.push_back(native_call(hear_lookup,0x161c79,0x160cb0,0));
    hooks.push_back(native_call(body_lookup,0x161d7a,0x160cb0,0));
    hooks.push_back(native_call(hear_format,0x161e42,0x10d0,3));
    auto finish=instruction(build_finish,0x161e74,{0xb8,0,0,0,0});
    const auto body=address(at<char>(0xa224eb0));
    std::memcpy(finish.expected+1,&body,4);
    hooks.push_back(finish);
    // This LEA is reached only after the native .KEY. comparison succeeds.
    // Seven mood slots and the native selected-default slot remain untouched.
    hooks.push_back(instruction(chat_selected,0x1616c4,{0x8d,0x85,0xf8,0xfb,0xff,0xff}));
    hooks.push_back(native_call(chat_expand,0x16168d,0x161330,0));
    hooks.push_back(instruction(chat_finish,0x1616b1,{0x8b,0x4d,0xfc,0x8b,0xc6}));
    hooks.push_back(instruction(chat_enter,0x161483,{0xb8,0x1c,0x38,0,0}));
    hooks.push_back(instruction(lookup_plain_selected,0x161056,{0xbf,1,0,0,0}));
    hooks.push_back(instruction(lookup_branch_selected,0x16110e,{0xbf,1,0,0,0}));
    // This copy instruction is confined to the native debug-selector branch.
    // Its loop target is 561160, outside the replaced instruction bytes.
    auto debug_selector=instruction(lookup_debug_selector,0x16116a,{0x88,0x88,0,0,0,0});
    const auto selector_owner=address(at<char>(0xa2d0497));
    std::memcpy(debug_selector.expected+2,&selector_owner,4);
    hooks.push_back(debug_selector);
    hooks.push_back(instruction(lookup_diagnostic,0x1612e6,{0x8d,0x85,0xf8,0xeb,0xff,0xff}));
    auto hear_selected=instruction(lookup_hear_selected,0x161281,{0xb9,0,0,0,0});
    const auto hear=address(at<char>(0xa2248b8));
    std::memcpy(hear_selected.expected+1,&hear,4);
    hooks.push_back(hear_selected);
    hooks.push_back(native_call(herbal_effect_name,0x3c802,0xf6510,0));
    hooks.push_back(native_call(quest_expand,0x13a804,0x161330,0));
}

void begin_lookup(Build& build) {
    // 560CB0 initially constructs the native key/selector diagnostic. Its
    // selected-body and missing-file paths below replace that actual origin.
    build.lookup_origin=LookupOrigin::key_reference;
    build.lookup_hear=false;
}

MessageText lookup_source(const Build& build,const char* key,const char* original) {
    switch(build.lookup_origin) {
    case LookupOrigin::selected_template:return message_source_template(key,original);
    case LookupOrigin::diagnostic:return message_source_bound(original);
    case LookupOrigin::key_reference:
    case LookupOrigin::debug_selector:return message_source_identity(original);
    }
    return {};
}
Text* expanding_text(u32 owner) {
    // 561330 is also called for business keys and unrelated text. Only these
    // buffers inside their already-entered native resource scopes qualify.
    for(auto i=builds.rbegin();i!=builds.rend();++i) {
        auto& build=*i;
        if(build.body.owner==owner) return &build.body;
        if(build.hear.owner==owner && build.hear.present) return &build.hear;
    }
    for(auto i=chats.rbegin();i!=chats.rend();++i) {
        auto& chat=*i;
        if(chat.active && chat.body.present && chat.body.owner==owner) return &chat.body;
    }
    return nullptr;
}

struct ReorderedPart {u32 child;const char* before;};
struct ReorderedTemplate {
    const char* key;const char* source;
    std::vector<const char*> display_units;
    std::vector<ReorderedPart> native_parts;
};
const ReorderedTemplate reordered_templates[]{
#include "windows_message_reordered_templates.inc"
};
const std::string native_only_key(1,'\0');
const ReorderedTemplate* reordered_template(const Text& text,const std::string& source) {
    const auto selector=text.key.find(':');
    for(const auto& entry:reordered_templates)
        if(text.key.compare(0,selector,entry.key)==0 && source==entry.source) return &entry;
    return nullptr;
}
struct ReorderedLocation {const ReorderedPart* part;std::size_t offset;};
ReorderedLocation reordered_part(const ReorderedTemplate& entry,const Text& text,std::size_t position) {
    std::size_t start=0;
    for(const auto& part:entry.native_parts) {
        start+=std::strlen(part.before);
        const auto end=start+text.source.children[part.child].original.size();
        if(position<end) return {&part,position-start};
        start=end;
    }
    return {nullptr,0};
}
void prepare_reordered_template(Text& text) {
    if(text.source.kind!=native_message_source::Kind::lookup ||
       text.source.component!=TextComponent::message_template) return;
    const auto* entry=reordered_template(text,text.source.original);
    if(!entry) return;
    const auto original=text.source.original;
    auto pattern=std::move(text.source);
    text.source={};text.source.kind=native_message_source::Kind::format;text.source.original=original;
    text.source.children.push_back(std::move(pattern));
    for(const auto* token:entry->display_units) {
        text.source.syntax.emplace_back(token);
        text.source.children.push_back(native_message_source::original(token));
    }
}

bool enclosed(const std::string& text,std::size_t position,char open,char close) {
    const auto left=text.rfind(open,position);
    const auto right=text.rfind(close,position);
    return left!=std::string::npos && (right==std::string::npos || left>right);
}

std::string native_marker(const Text& text,char open,char close) {
    const auto* input=ptr<const char>(text.owner);
    const auto* first=std::strchr(input,open);
    const auto* last=std::strchr(input,close);
    const std::string raw(first,static_cast<std::size_t>(last-first)+1);
    return message_source_utf8(raw.c_str());
}

Status expand_observed_tag(Text& text,const char* tag,const char* value) {
    const auto token=native_marker(text,'<','>');
    const auto position=text.source.original.find(token);
    if(text.key==native_only_key) {
        text.source.original.replace(position,token.size(),message_source_utf8(value));
        return text.status;
    }
    const bool selector=enclosed(text.source.original,position,'[',']');
    const bool sound=enclosed(text.source.original,position,'{','}');
    // The confirmed quest and chat callers consume these expanded values as
    // display text; unlike 561B00, they do not expand bracket selectors.
    // The speech and diagnostic callers still pass sound markers to F6510.
    const bool control=text.key!="quest-tagged-reply.native" &&
        text.query!="chat.direct-display.native" &&
        (sound || (selector && text.query!="chat.message-display.native"));
    auto replacement=control ?
        message_source_identity(value) : message_source_tag(tag,value);
    if(text.source.kind==native_message_source::Kind::format) {
        const auto* entry=reordered_template(text,text.source.children.front().original);
        if(entry) if(const auto location=reordered_part(*entry,text,position);location.part) {
            auto& child=text.source.children[location.part->child];
            if(child.original.compare(location.offset,token.size(),token)!=0) {
                auto original=text.source.original;
                original.replace(position,token.size(),message_source_utf8(value));
                text.source=native_message_source::unavailable(std::move(original));
                text.key=native_only_key;
                return text.status;
            }
            text.source.original.replace(position,token.size(),replacement.original);
            child=native_message_source::replace_first(std::move(child),token,std::move(replacement));
            return text.status;
        }
    }
    if(text.key=="quest-tagged-reply.native" &&
       text.source.kind==native_message_source::Kind::format) {
        const auto& pattern=text.source.children.front().original;
        const bool animal=pattern=="It is not your {0} being lost, {1}, but we would surely appreciate some help.";
        const bool messenger=pattern=="Got the reply from {0} yet, {1}, huh?";
        if(animal || messenger) {
            // Both native sentences put the name before plr_identity; their
            // Chinese templates put that identity first. Select the original
            // field before translating, so tags inside a name stay there.
            const auto prefix=animal ? std::strlen("It is not your ") : std::strlen("Got the reply from ");
            const auto child=position<prefix+text.source.children[2].original.size() ? 2u : 1u;
            if(text.source.children[child].original.find(token)==std::string::npos) {
                auto original=text.source.original;
                original.replace(position,token.size(),message_source_utf8(value));
                text.source=native_message_source::unavailable(std::move(original));
                text.key=native_only_key;
                return text.status;
            }
            text.source.original.replace(position,token.size(),replacement.original);
            text.source.children[child]=native_message_source::replace_first(
                std::move(text.source.children[child]),token,std::move(replacement));
            return text.status;
        }
    }
    text.source=native_message_source::replace_first(std::move(text.source),token,std::move(replacement));
    return text.status;
}

Status selected_subvalue(Text& text,const NativeEvent& event) {
    if(event.phase==NativePhase::before) {
        begin_lookup(builds.back());text.query=ptr<char>(event.frame->ecx);return text.status;
    }
    auto selected=lookup_source(builds.back(),text.query.c_str(),ptr<char>(event.frame->eax));
    const auto token=native_marker(text,'[',']');
    if(text.key==native_only_key) {
        text.source.original.replace(text.source.original.find(token),token.size(),selected.original);
        text.query.clear();return text.status;
    }
    if(text.source.kind==native_message_source::Kind::format) {
        const auto* entry=reordered_template(text,text.source.children.front().original);
        if(entry) {
            const auto position=text.source.original.find(token);
            if(const auto location=reordered_part(*entry,text,position);location.part) {
                auto& child=text.source.children[location.part->child];
                if(child.original.compare(location.offset,token.size(),token)!=0) {
                    auto original=text.source.original;
                    original.replace(position,token.size(),selected.original);
                    text.source=native_message_source::unavailable(std::move(original));
                    text.key=native_only_key;
                    text.query.clear();return text.status;
                }
                text.source.original.replace(position,token.size(),selected.original);
                child=native_message_source::replace_first(std::move(child),token,std::move(selected));
                text.query.clear();return text.status;
            }
        }
    }
    text.source=native_message_source::replace_first(std::move(text.source),token,std::move(selected));
    text.query.clear();return text.status;
}
Status finish_build() {
    auto& build=builds.back();
    const auto status=build.body.status!=Status::ok ? build.body.status : build.hear.status;
    if(status==Status::ok) {
        message_bind_source(ptr<char>(build.body.owner),build.body.source);
        windows_message_values::observe_value(build.callsite,0x161b00,
            ptr<char>(build.body.owner),build.body.source);
        if(build.hear.present)
            message_bind_source(ptr<char>(build.hear.owner),build.hear.source);
    }
    // The caller's native owner now carries the semantic association through
    // message_bind_source. No completed message is retained in this observer.
    builds.pop_back();
    return status;
}

Status dispatch(const NativeEvent& event,DispatchResult&,bool& handled) {
    handled=event.id>=build_begin && event.id<=quest_expand;
    if(!handled) return Status::ok;
    switch(event.id) {
    case quest_expand:
        if(event.phase==NativePhase::before) {
            chats.emplace_back();
            auto& chat=chats.back();
            chat.body.owner=event.frame->ecx;
            chat.body.key="quest-tagged-reply.native";
            // 53A7F1 has just copied this reply into the native local.
            windows_messages::values.erase(chat.body.owner);
            chat.active=windows_conversation_sources::quest_tag_source(
                ptr<char>(chat.body.owner),chat.body.source);
            if(chat.active && chat.body.source.key=="quest-native-original")
                chat.body.key=native_only_key;
            chat.body.present=chat.active;
        } else {
            auto& chat=chats.back();
            if(chat.active) {
                auto source=native_message_source::concat({std::move(chat.body.source)});
                source.key="quest-tagged-reply.native";
                message_bind_source(ptr<char>(chat.body.owner),std::move(source));
            }
            chats.pop_back();
        }
        return Status::ok;
    case herbal_effect_name:
        // 43B9D0's final loop passes each record's +1 name field (CCB stride).
        if(event.phase==NativePhase::before) {
            const auto* native=ptr<char>(event.frame->ecx);
            message_bind_source(native,message_source_lookup("herbal.effect",native));
        }
        return Status::ok;
    case build_begin:
        if(event.phase==NativePhase::before) {
            builds.emplace_back();
            auto& build=builds.back();
            build.active=true;
            build.callsite=*ptr<u32>(event.frame->ebp+4)-address(at<char>(0))-5;
            build.body.owner=address(at<char>(0xa224eb0));
            build.hear.owner=address(at<char>(0xa2248b8));
        }
        return Status::ok;
    case initial_lookup: {
        auto& build=builds.back();
        if(event.phase==NativePhase::before) {
            begin_lookup(build);
            // The preceding 561330 has already expanded parameters in KEY.
            build.body.key=ptr<char>(event.frame->ecx);
            build.hear.key=build.body.key;
            return Status::ok;
        }
        build.body.present=true;
        build.body.source=lookup_source(build,build.body.key.c_str(),ptr<char>(event.frame->eax));
        prepare_reordered_template(build.body);
        build.hear.present=build.lookup_hear;
        if(build.hear.present) {
            build.hear.source=message_source_template(build.hear.key.c_str(),ptr<char>(build.hear.owner));
            prepare_reordered_template(build.hear);
        }
        return build.body.status!=Status::ok ? build.body.status : build.hear.status;
    }
    case tag_value:
        if(event.phase==NativePhase::after) {
            auto* text=expanding_text(event.frame->ebx);
            if(text) {
                // 561330's EBP-68 local contains the exact tag passed in ECX
                // at 5613D4; 5601C0 reads it without modifying it. EBX remains
                // that caller's original buffer and EAX is its actual value.
                return expand_observed_tag(*text,ptr<char>(event.frame->ebp-0x68),
                    ptr<char>(event.frame->eax));
            }
        }
        return Status::ok;
    case hear_lookup:
        return selected_subvalue(builds.back().hear,event);
    case body_lookup:
        return selected_subvalue(builds.back().body,event);
    case hear_format: {
        auto& build=builds.back();
        // Only the actual 561E42 branch consumes A622A50, and only for HEAR.
        // The main body keeps its %s for its caller's separate native sprintf.
        if(event.phase==NativePhase::before) {
            if(build.hear.status!=Status::ok) return build.hear.status;
            auto argument=message_source_tag("%s",ptr<char>(event.arguments[2]));
            build.hear.source=native_message_source::replace_first(
                std::move(build.hear.source),"%s",std::move(argument));
        }
        return build.hear.status;
    }
    case build_finish:
        return finish_build();
    case chat_enter:
        chats.emplace_back();
        chats.back().body.key=ptr<char>(event.frame->ecx);
        {
            // 561480 returns to the native dialogue, speech, greeting or
            // diagnostic display paths at these direct 3.89.1 call sites.
            static constexpr u32 sites[]{
                0x2616a,0x264d3,0x13699a,0x136d67,0x138d2b,0x138e0f,
                0x13bb90,0x13bcfc,0x13bd4e,0x13d2fc,0x13daaa,0x13dd1a,
                0x13de24,0x13dfea,0x13e006,0x13e138,0x13e897,0x140379,
                0x1405d0,0x1405ff,0x1408a1,0x1408e5,0x140921,0x14098b,
                0x1409d5,0x140a1e,0x140aaf,0x140ac5,0x140f2c,0x140f5f,
                0x140f92,0x141013,0x141038,0x1410e0,0x141303,0x141347,
                0x141395,0x1415a6,0x1416f6,0x141707,0x177c2c,0x177c3d,
                0x177c4e,0x1796ac,0x1796bd
            };
            static constexpr u32 message_sites[]{0x2616a,0x264d3,0x177c2c,
                0x177c3d,0x177c4e,0x1796ac,0x1796bd};
            const auto site=*ptr<const u32>(event.frame->ebp+4)-static_cast<u32>(host->image_base)-5;
            if(std::find(std::begin(sites),std::end(sites),site)!=std::end(sites))
                chats.back().body.query=std::find(std::begin(message_sites),std::end(message_sites),site)!=
                    std::end(message_sites) ? "chat.message-display.native" : "chat.direct-display.native";
        }
        return Status::ok;
    case chat_selected: {
        auto& chat=chats.back();
        chat.active=true;
        chat.body.owner=*ptr<u32>(event.frame->ebp-0x3814);
        return Status::ok;
    }
    case chat_expand: {
        auto& chat=chats.back();
        if(chat.active && event.phase==NativePhase::before) {
            const auto* source=ptr<char>(chat.body.owner);
            // An empty native selection has no body to translate. The game
            // subsequently constructs its own diagnostic at 5616A9.
            chat.body.present=*source!='\0';
            if(chat.body.present)
                chat.body.source=message_source_template(chat.body.key.c_str(),source);
        }
        if(chat.active && event.phase==NativePhase::after) {
            // 56169E tests the length of this just-expanded native result.
            // Empty output selects 5616A9's native diagnostic, including when
            // a previously nonempty template consisted entirely of tags.
            chat.body.present=*ptr<char>(chat.body.owner)!='\0';
        }
        return chat.body.status;
    }
    case chat_finish: {
        auto& chat=chats.back();
        const auto status=chat.body.status;
        if(chat.active && chat.body.present && status==Status::ok) {
            auto source=std::move(chat.body.source);
            if(chat.body.key=="TRADE_DEAL" || chat.body.key=="TRADE_GENEROUS_DEAL" ||
               chat.body.key=="TRADE_LETS_BARTER" || chat.body.key=="TRADE_ACCEPT_OFFER" ||
               chat.body.key=="TRADE_BRIEFING" || chat.body.key=="TRADE_STOPPAGE" ||
               chat.body.key=="TRADE_BANNED" || chat.body.key=="DROP_OUR_GOODS" ||
               chat.body.key=="NPC_CAN_TRADE" || chat.body.key=="NPC_CANT_TRADE" ||
               chat.body.key=="DELIVER_COMP" || chat.body.key=="DELIVER_GENERAL" ||
               chat.body.key=="DELIVER_HELP" || chat.body.key=="INTRODUCTION_REMARK" ||
               chat.body.key=="FAILED_PAYMENT" || chat.body.key=="MISCHIEF_TELL_OFF" ||
               chat.body.key=="ADULT_TOPIC" || chat.body.key=="MURDER_CHARGE" ||
               chat.body.key=="BANISH_PRECAUTION" || chat.body.key=="MURDER_SUSPICION" ||
               chat.body.key=="THEFT_CHARGE" || chat.body.key=="THEFT_SUSPICION" ||
               chat.body.key=="GREET_QUERY" || chat.body.key=="LOWREP_REFUSAL" ||
               chat.body.key=="BLACKSMITH_UNCLAIMED_ORDER" || chat.body.key=="GREET" ||
               chat.body.key=="GREET_MORNING" || chat.body.key=="GREET_NIGHT" ||
               chat.body.key=="GREET_LONG_TIME" || chat.body.key=="GREET_LONGER_TIME") {
                source=native_message_source::concat({std::move(source)});
                source.key="trade-resource.native";
            }
            message_bind_source(ptr<char>(chat.body.owner),std::move(source));
        }
        chats.pop_back();
        return status;
    }
    case lookup_plain_selected:
    case lookup_branch_selected:
        builds.back().lookup_origin=LookupOrigin::selected_template;
        return Status::ok;
    case lookup_debug_selector:
        builds.back().lookup_origin=LookupOrigin::debug_selector;
        return Status::ok;
    case lookup_diagnostic:
        builds.back().lookup_origin=LookupOrigin::diagnostic;
        return Status::ok;
    case lookup_hear_selected:
        builds.back().lookup_hear=true;
        return Status::ok;
    default: return Status::ok;
    }
}
}
