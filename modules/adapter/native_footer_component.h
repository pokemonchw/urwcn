#pragma once
#include "native_component_model.h"
#include "native_image_component.h"

namespace urwcn::adapter::native_footer_component {
using Handle=u32;
using native_text_resource::SourceKey;
using native_text_resource::TextSource;
// The existing footer source retains text and component inputs; its paint
// implementation also calculates spacing and placement. This independent
// Mod layout is pending correction under the native UI ownership requirement;
// see 20261111-conversation-all-text.md.
struct Source {
    SourceKey source;
    native_component_model::Handle panel,production;
    native_image_component::Handle logo;
    TextSource credit,version;
};
struct Services {
    native_text_resource::Resolve resolve;
    native_text_resource::EncodeOriginal encode_original;
    Status (*measure)(const char*,std::int32_t&);
    Status (*sprite)(std::int32_t x,std::int32_t y);
    void (*enter)(Handle,u32 outline);
    Status (*leave)(Handle);
};
void initialize(std::uintptr_t image_base);
void configure(const Services&);
// Invoked only after the complete native 1250E0 footer has constructed all
// three dependencies. The live source map owns the returned borrowed handle.
Handle upsert(const Source&);
const Source& get(Handle);
void retain(Handle);
void release(Handle);
void remove_owner(u64);
// Ordinary construction and locale materialization invoke this same method.
Status paint(Handle);
std::vector<std::uint8_t> save();
// Restored dependencies already include their serialized owning references.
void restore(const void* payload);
void shutdown();
}
