#pragma once
#include "native_component_model.h"
#include "native_menu_model.h"
#include "native_text_resource.h"
#include <variant>

namespace urwcn::adapter::native_renderer_component_model {
using native_text_resource::SourceKey;
using native_text_resource::TextSource;
using native_component_model::LayoutValue;
using native_component_model::NativeAnchor;
using native_component_model::ParagraphSource;
using Handle=u32;
enum class Kind : u32 { panel,paragraph,text_block,heading,marked_button,label_box };
enum class TargetKind:u32 { texture,software_surface };

// Native owner fields and their lifetime are retained for the existing
// component/scene bookkeeping. The high-density text target is not yet
// confirmed; the remaining bookkeeping is subject to the UI ownership audit.
struct TargetSource {
    u64 lifetime;
    u32 renderer_owner_rva,texture_owner_rva;
    TargetKind kind=TargetKind::texture;
    u32 surface_owner_rva{};
};
struct PanelInputs {
    NativeAnchor origin;LayoutValue width,height;u32 flags,color;
    native_component_style::PanelStyle style;
};
struct ParagraphInputs { NativeAnchor origin;LayoutValue width,height;u32 color,style; };
struct TextBlockInputs { NativeAnchor anchor;u32 color,style; };
struct LabelBoxInputs { NativeAnchor origin;LayoutValue width;u32 color; };
struct HeadingInputs {};
// CFD10 itself identifies a row by its original action. A Flow rebuild can
// change that row's index; the native action and the explicit menu owner stay
// its identity. The current native index is resolved inside that owner.
struct MarkedRowSource { native_menu_model::Handle owner;u32 action; };
struct MarkedButtonInputs { NativeAnchor origin;MarkedRowSource row; };
using Inputs=std::variant<PanelInputs,ParagraphInputs,TextBlockInputs,HeadingInputs,MarkedButtonInputs,LabelBoxInputs>;
struct Component {
    SourceKey source;TargetSource target;Kind kind;Inputs inputs;
    TextSource text;ParagraphSource paragraph;
};

void initialize(std::uintptr_t image_base);
Handle upsert_panel(SourceKey,TargetSource,const PanelInputs&,const TextSource&);
Handle upsert_paragraph(SourceKey,TargetSource,const ParagraphInputs&,const ParagraphSource&);
Handle upsert_text_block(SourceKey,TargetSource,const TextBlockInputs&,const TextSource&);
Handle upsert_label_box(SourceKey,TargetSource,const LabelBoxInputs&,const TextSource&);
Handle upsert_heading(SourceKey,TargetSource,const TextSource&);
Handle upsert_marked_button(SourceKey,TargetSource,const MarkedButtonInputs&,const TextSource&);
const Component& get(Handle);
// Borrow the neutral input of this already constructed native component.
// This neither traverses a page nor paints a renderer owner.
const Component& current(SourceKey);
u32 display_style(Handle);
// Complete CFD10 writes its own native row instead of entering CF990.
// Accept that row's canonical label after its ordinary/full locale consume.
void commit_native_row(Handle);
void retain(Handle);
void release(Handle);
void remove(Handle);
void remove_owner(u64);
// Detached owning reference. The cache freezes neutral target/Menu resources;
// its Menu snapshot retains the same actual logical input owner, so rebuilding
// resources never installs a former selection as a separate input view.
Handle snapshot(Handle,TargetSource,native_menu_model::Handle menu_snapshot);

struct PaintServices {
    native_text_resource::Resolve resolve;
    Status (*encode_original)(const char*,std::vector<char>&);
    Status (*paragraph_words)(std::vector<char>&);
    void (*enter)(Handle,Kind,u32 style);
    void (*leave)(Handle,Kind);
};
struct PreparedText { std::vector<std::vector<char>> fragments; };
// Ordinary construction borrows these bytes for the complete native call.
Status prepare(Handle,const PaintServices&,PreparedText&);
std::vector<std::uint8_t> save();
void restore(const void*);
void shutdown();
}
