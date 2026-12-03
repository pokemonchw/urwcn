// Windows 3.89.1 NPC_SAYS / NPC_SHOUTS share A622A50 with the HEAR
// resource formatter. Observe the native copy before either resource is built.
// Evidence: build/analysis/speech-debt-20261203/00425720.c and 004258b0.c.
namespace windows_conversation_sources { Status source(const char*,MessageText&); }
namespace windows_npc_speech {
enum Hook:u32 { shout_copy=0x18860,say_copy };
MessageText source(const char* input) {
    const auto found=windows_messages::values.find(address(input));
    if(found!=windows_messages::values.end() && found->second.source==input) return found->second.text;
    MessageText speech;
    if(windows_conversation_sources::source(input,speech)==Status::ok) return speech;
    return message_source_bound(input);
}
void append_hooks(std::vector<HookSpec>& hooks) {
    if(!windows_build::is_3891()) return;
    for(const auto [id,site]:{std::pair{shout_copy,0x2574Du},std::pair{say_copy,0x258DCu}}) {
        auto copy=native_name_input::instruction(id,site,{0xBA,0,0,0,0});
        const auto destination=address(at<char>(0xA222A50));
        std::memcpy(copy.expected+1,&destination,4);hooks.push_back(copy);
    }
}
Status dispatch(const NativeEvent& event,DispatchResult&,bool& handled) {
    handled=event.id==shout_copy || event.id==say_copy;
    if(!handled) return Status::ok;
    const auto* input=ptr<const char>(event.frame->edi);
    message_bind_copy(at<char>(0xA222A50),input,source(input));
    return Status::ok;
}
}
