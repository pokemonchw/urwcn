#include "native_hud_icons.h"
#include <algorithm>
#include <cstring>
#include <map>

namespace urwcn::adapter::native_hud_icons {
namespace {
constexpr u32 hud_surface=0x61BBB04,overlay_texture=0x61BBAF4;
constexpr u32 direction_field=0xA384110,activity_records=0x61A8CC4;
enum Hook:u32 { direction_begin=0x5A00,direction_branch,direction_end,
    overlay_begin,overlay_end,activity_age,activity_alpha,activity_end };
struct Version {u32 references;IconSource source;};
std::uintptr_t base{};
OwnerSource owner_source{};Constructed constructed{};
Handle next_handle=1,direction_current{},overlay_current{},activity_current{};
std::map<Handle,Version> icons;
std::map<SourceKey,Handle> current_sources;
const u32* borrowed_direction{};
template<class T> T& native(u32 rva) {return *reinterpret_cast<T*>(base+rva);}
Handle upsert(IconSource source) {
    const auto found=current_sources.find(source.key);
    if(found!=current_sources.end()) {
        auto& version=icons.find(found->second)->second;
        if(version.references==1) {version.source=std::move(source);return found->second;}
        const auto previous=found->second,handle=next_handle++;
        icons.emplace(handle,Version{1,std::move(source)});found->second=handle;release(previous);return handle;
    }
    const auto handle=next_handle++;current_sources.emplace(source.key,handle);
    icons.emplace(handle,Version{1,std::move(source)});return handle;
}
Handle construct(Kind kind,u32 record,u32 alpha) {
    const auto field=kind==Kind::direction ? hud_surface:overlay_texture;
    const auto target=owner_source(field);
    const SourceKey key{target.lifetime,kind==Kind::activity ? activity_records+record*4u:direction_field,
        static_cast<u32>(kind)};
    return upsert({key,target,kind,record,alpha});
}
HookSpec instruction(u32 id,u32 rva,std::initializer_list<std::uint8_t> bytes) {
    HookSpec hook{id,HookKind::inline_code,rva,0,0,static_cast<u32>(bytes.size()),{}};
    std::copy(bytes.begin(),bytes.end(),hook.expected);return hook;
}
void absolute(std::vector<HookSpec>& hooks,u32 id,u32 site,std::initializer_list<std::uint8_t> bytes,u32 offset,u32 field) {
    auto hook=instruction(id,site,bytes);const auto value=static_cast<u32>(base+field);
    std::memcpy(hook.expected+offset,&value,4);hooks.push_back(hook);
}
template<class T> void append(std::vector<std::uint8_t>& output,T value) {
    const auto* data=reinterpret_cast<const std::uint8_t*>(&value);output.insert(output.end(),data,data+sizeof(value));
}
template<class T> T read(const std::uint8_t*& input) {T value;std::memcpy(&value,input,sizeof(value));input+=sizeof(value);return value;}
void write_source(std::vector<std::uint8_t>& output,const IconSource& source) {
    append(output,source.key.owner);append(output,source.key.native_source);append(output,source.key.field);
    append(output,source.target.lifetime);append(output,source.target.renderer_owner_rva);append(output,source.target.texture_owner_rva);
    append(output,source.target.kind);append(output,source.target.surface_owner_rva);
    append(output,source.kind);append(output,source.native_record);append(output,source.alpha);
}
IconSource read_source(const std::uint8_t*& input) {
    const auto owner=read<u64>(input),native_source=read<u64>(input);const auto field=read<u32>(input);
    const auto lifetime=read<u64>(input);const auto renderer=read<u32>(input),texture=read<u32>(input);
    const auto target_kind=read<native_renderer_component_model::TargetKind>(input);const auto surface=read<u32>(input);
    const auto kind=read<Kind>(input);const auto record=read<u32>(input),alpha=read<u32>(input);
    return {{owner,native_source,field},{lifetime,renderer,texture,target_kind,surface},kind,record,alpha};
}
}
void configure(std::uintptr_t image_base,OwnerSource owner,Constructed callback) {
    base=image_base;owner_source=owner;constructed=callback;next_handle=1;
    icons.clear();current_sources.clear();direction_current=overlay_current=activity_current=0;
    borrowed_direction=nullptr;
}
void borrow_direction(const u32* input) {borrowed_direction=input;}
void append_hooks(std::vector<HookSpec>& hooks) {
    absolute(hooks,direction_begin,0xFAF04,{0xA1,0,0,0,0},1,0x619F97C);
    absolute(hooks,direction_branch,0xFAFB3,{0x8B,0x1D,0,0,0,0},2,0x18C1D0);
    absolute(hooks,direction_end,0xFAFE2,{0xFF,0x35,0,0,0,0},2,overlay_texture);
    hooks.push_back(instruction(overlay_begin,0xFB01C,{0x66,0x0F,0x6E,0xC6,0xF3,0x0F,0xE6,0xC0}));
    hooks.push_back(instruction(overlay_end,0xFB052,{0x33,0xF6,0x0F,0x1F,0x40,0}));
    absolute(hooks,activity_age,0xFB115,{0xA1,0,0,0,0},1,0xA32B180);
    absolute(hooks,activity_alpha,0xFB166,{0xFF,0x35,0,0,0,0},2,0x61BBAF8);
    absolute(hooks,activity_end,0xFB1EB,{0x6A,0,0xFF,0x35,0,0,0,0},4,0xA2110CC);
}
Status dispatch(const NativeEvent& event,DispatchResult&,bool& handled) {
    handled=event.id>=direction_begin && event.id<=activity_end;
    if(!handled || event.phase!=NativePhase::inline_before) return Status::ok;
    switch(event.id) {
    case direction_begin:
        direction_current=construct(Kind::direction,borrowed_direction ? *borrowed_direction : native<u32>(direction_field),255);
        if(!borrowed_direction) native<u32>(direction_field)=prepare(direction_current).native_record;
        break;
    case direction_end:constructed(hud_surface,direction_current);break;
    case overlay_begin:
        overlay_current=construct(Kind::overlay_direction,borrowed_direction ? *borrowed_direction : native<u32>(direction_field),255);
        if(!borrowed_direction) native<u32>(direction_field)=prepare(overlay_current).native_record;
        break;
    case overlay_end:constructed(overlay_texture,overlay_current);break;
    case activity_alpha: {
        const auto alpha=*reinterpret_cast<const u32*>(static_cast<std::uintptr_t>(event.frame->esp));
        activity_current=construct(Kind::activity,event.frame->esi,alpha);
        const auto input=prepare(activity_current);event.frame->esi=input.native_record;
        *reinterpret_cast<u32*>(static_cast<std::uintptr_t>(event.frame->esp))=input.alpha;break;
    }
    case activity_end:constructed(overlay_texture,activity_current);break;
    case direction_branch:case activity_age:break;
    }
    return Status::ok;
}
const SourceKey& source(Handle handle) {return get(handle).key;}
const IconSource& get(Handle handle) {return icons.find(handle)->second.source;}
PreparedIcon prepare(Handle handle) {const auto& value=get(handle);return {value.native_record,value.alpha};}
void retain(Handle handle) {++icons.find(handle)->second.references;}
void release(Handle handle) {const auto value=icons.find(handle);if(--value->second.references==0) icons.erase(value);}
Handle snapshot(Handle handle,TargetSource target) {
    auto value=get(handle);value.target=target;value.key.owner=target.lifetime;
    const auto copy=next_handle++;icons.emplace(copy,Version{1,std::move(value)});return copy;
}
void remove_owner(u64 owner) {
    for(auto entry=current_sources.begin();entry!=current_sources.end();) {
        if(entry->first.owner==owner) {const auto handle=entry->second;entry=current_sources.erase(entry);release(handle);}
        else ++entry;
    }
}
std::vector<std::uint8_t> save() {
    std::vector<std::uint8_t> output;append(output,next_handle);append(output,static_cast<u32>(icons.size()));
    append(output,static_cast<u32>(current_sources.size()));
    for(const auto& [handle,version]:icons) {append(output,handle);append(output,version.references);write_source(output,version.source);}
    for(const auto& [key,handle]:current_sources) {append(output,key.owner);append(output,key.native_source);append(output,key.field);append(output,handle);}
    return output;
}
void restore(const void* payload) {
    auto* input=static_cast<const std::uint8_t*>(payload);next_handle=read<u32>(input);
    const auto count=read<u32>(input),sources=read<u32>(input);icons.clear();current_sources.clear();borrowed_direction=nullptr;
    for(u32 i=0;i<count;++i) {const auto handle=read<u32>(input),references=read<u32>(input);icons.emplace(handle,Version{references,read_source(input)});}
    for(u32 i=0;i<sources;++i) {const auto owner=read<u64>(input),native_source=read<u64>(input);const auto field=read<u32>(input),handle=read<u32>(input);
        current_sources.emplace(SourceKey{owner,native_source,field},handle);}
}
void shutdown() {icons.clear();current_sources.clear();borrowed_direction=nullptr;base=0;owner_source=nullptr;constructed=nullptr;}
}
