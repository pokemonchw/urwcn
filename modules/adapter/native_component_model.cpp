#include "native_component_model.h"
#include "native_component_calls.h"
#include "native_paragraph.h"
#include "native_menu_model.h"
#include "native_menu_component.h"
#include <algorithm>
#include <cstring>
#include <map>
#include <utility>

namespace urwcn::adapter::native_component_model {
namespace {
std::uintptr_t base{};
Handle next_handle=1;
struct Version { u32 references;Component component; };
std::map<Handle,Version> models;
std::map<SourceKey,Handle> current_sources;
std::vector<SourceBinding> bindings;

struct Writer {
    std::vector<std::uint8_t> bytes;
    template<class T> void scalar(T value) {
        const auto* p=reinterpret_cast<const std::uint8_t*>(&value);
        bytes.insert(bytes.end(),p,p+sizeof(value));
    }
    void string(const std::string& value) {
        scalar(static_cast<u32>(value.size()));
        bytes.insert(bytes.end(),value.begin(),value.end());
    }
    void key(SourceKey value) { scalar(value.owner);scalar(value.native_source);scalar(value.field); }
    void text(const TextSource& value) {
        scalar(static_cast<u32>(value.component));string(value.original);string(value.value);
        scalar(value.has_value?1u:0u);scalar(static_cast<u32>(value.policy));
        string(value.prefix);string(value.suffix);
    }
    void layout(const LayoutValue& value) {
        scalar(static_cast<u32>(value.source));scalar(value.input);scalar(value.rva);
    }
    void anchor(const NativeAnchor& value) { layout(value.x);layout(value.y); }
    void style(const native_component_style::PanelStyle& value) {
        scalar(value.background_mode);scalar(value.title_fill_color);
    }
    void style(const native_component_style::ButtonStyle& value) {
        scalar(value.suffix_color);scalar(value.suffix_outline);
    }
    void inputs(const PanelInputs& value) {
        anchor(value.origin);layout(value.width);layout(value.height);scalar(value.flags);scalar(value.color);style(value.style);
    }
    void inputs(const LegacyPanelInputs& value) {
        anchor(value.origin);layout(value.width);layout(value.height);scalar(value.flags);style(value.style);
    }
    void inputs(const ButtonInputs& value) { anchor(value.origin);scalar(value.outline);style(value.style); }
    void inputs(const ParagraphInputs& value) {
        anchor(value.origin);layout(value.width);layout(value.height);scalar(value.color);scalar(value.outline);
    }
    void inputs(const CenteredTextInputs& value) {
        anchor(value.origin);layout(value.width);scalar(value.color);scalar(value.outline);
    }
    void inputs(const TextBlockInputs& value) { anchor(value.anchor);scalar(value.color);scalar(value.outline); }
    void inputs(const StatisticLabelInputs& value) { layout(value.y);scalar(value.value); }
    void inputs(const ActionButtonInputs& value) {
        scalar(value.menu);scalar(value.action);scalar(static_cast<u32>(value.locator));scalar(value.row_id);anchor(value.origin);style(value.style);
    }
    void inputs(const NativeHeadingInputs& value) { style(value.style); }
    void inputs(const CompoundHintInputs& value) { anchor(value.origin);scalar(value.color);style(value.style); }
    void inputs(const TitleStripInputs& value) { anchor(value.origin);layout(value.width);scalar(value.mode);style(value.style); }
    void inputs(const ScaleRulerInputs& value) { anchor(value.origin);layout(value.line_length); }
    void inputs(const WorldMapInputs& value) {
        scalar(value.world_x);scalar(value.world_y);scalar(value.step);scalar(value.mode);scalar(value.large_tiles);
    }
    void inputs(const WorldMapMarkerInputs& value) {
        scalar(value.step);scalar(value.selected_x);scalar(value.selected_y);scalar(value.view_x);scalar(value.view_y);
    }
    void inputs(const WorldMapControlsInputs& value) { scalar(value.step);scalar(value.color); }
    void inputs(const HudStatusCellInputs& value) {
        scalar(value.column);scalar(value.row);scalar(value.label_color);scalar(value.native_record);
        scalar(value.frame_color);scalar(value.shade_color);text(value.value);
        scalar(static_cast<u32>(value.display));text(value.current_value);scalar(value.value_color);
        scalar(value.amount);scalar(value.maximum);
    }
    void inputs(const HudStatusSummaryInputs& value) {
        scalar(value.layout);scalar(value.nutrition);scalar(value.hunger);scalar(value.thirst);
        scalar(value.vigour);scalar(value.warmth_bits);scalar(value.frame_color);scalar(value.shade_color);style(value.panel);
    }
    void inputs(const SkillInfoInputs& value) { layout(value.y);scalar(value.skill); }
    void inputs(const SkillOptionsInputs& value) { style(value.panel); }
    void inputs(const SkillHelpInputs& value) { style(value.panel); }
};
struct Reader {
    const std::uint8_t* cursor;
    template<class T> T scalar() {
        T value;std::memcpy(&value,cursor,sizeof(value));cursor+=sizeof(value);return value;
    }
    std::string string() {
        const auto size=scalar<u32>();
        std::string value(reinterpret_cast<const char*>(cursor),size);cursor+=size;return value;
    }
    SourceKey key() {
        const auto owner=scalar<u64>(),source=scalar<u64>();const auto field=scalar<u32>();
        return {owner,source,field};
    }
    TextSource text() {
        const auto component=static_cast<TextComponent>(scalar<u32>());
        auto original=string(),value=string();
        const bool has_value=scalar<u32>()!=0;
        const auto policy=static_cast<native_text_resource::TextPolicy>(scalar<u32>());
        auto prefix=string(),suffix=string();
        return {component,std::move(original),std::move(value),has_value,policy,std::move(prefix),std::move(suffix)};
    }
    LayoutValue layout() {
        const auto source=static_cast<LayoutSource>(scalar<u32>());
        const auto input=scalar<std::int32_t>();const auto rva=scalar<u32>();return {source,input,rva};
    }
    NativeAnchor anchor() { const auto x=layout(),y=layout();return {x,y}; }
    native_component_style::PanelStyle panel_style() {
        const auto background=scalar<u32>(),title=scalar<u32>();return {background,title};
    }
    native_component_style::ButtonStyle button_style() {
        const auto color=scalar<u32>(),outline=scalar<u32>();return {color,outline};
    }
    Inputs inputs(Kind kind) {
        using Decode=Inputs (*)(Reader&);
        static const Decode decoders[]{
            [](Reader& input)->Inputs {
                const auto origin=input.anchor();const auto width=input.layout(),height=input.layout();
                const auto flags=input.scalar<u32>(),color=input.scalar<u32>();
                return PanelInputs{origin,width,height,flags,color,input.panel_style()};
            },
            [](Reader& input)->Inputs {
                const auto origin=input.anchor();const auto width=input.layout(),height=input.layout();
                const auto flags=input.scalar<u32>();
                return LegacyPanelInputs{origin,width,height,flags,input.panel_style()};
            },
            [](Reader& input)->Inputs {
                const auto origin=input.anchor();const auto outline=input.scalar<u32>();
                return ButtonInputs{origin,outline,input.button_style()};
            },
            [](Reader& input)->Inputs {
                const auto origin=input.anchor();const auto width=input.layout(),height=input.layout();
                const auto color=input.scalar<u32>(),outline=input.scalar<u32>();
                return ParagraphInputs{origin,width,height,color,outline};
            },
            [](Reader& input)->Inputs {
                const auto origin=input.anchor();const auto width=input.layout();
                const auto color=input.scalar<u32>(),outline=input.scalar<u32>();
                return CenteredTextInputs{origin,width,color,outline};
            },
            [](Reader& input)->Inputs {
                const auto position=input.anchor();const auto color=input.scalar<u32>(),outline=input.scalar<u32>();
                return TextBlockInputs{position,color,outline};
            },
            [](Reader& input)->Inputs {
                const auto y=input.layout();const auto value=input.scalar<std::int32_t>();
                return StatisticLabelInputs{y,value};
            },
            [](Reader& input)->Inputs {
                const auto menu=input.scalar<u32>(),action=input.scalar<u32>();
                const auto locator=static_cast<ActionLocator>(input.scalar<u32>());const auto row=input.scalar<u32>();
                const auto position=input.anchor();return ActionButtonInputs{menu,action,locator,row,position,input.button_style()};
            },
            [](Reader& input)->Inputs { return NativeHeadingInputs{input.panel_style()}; },
            [](Reader& input)->Inputs { return NativeHeadingInputs{input.panel_style()}; },
            [](Reader& input)->Inputs {
                const auto position=input.anchor();const auto color=input.scalar<u32>();
                return CompoundHintInputs{position,color,input.button_style()};
            },
            [](Reader& input)->Inputs {
                const auto position=input.anchor();const auto width=input.layout();const auto mode=input.scalar<u32>();
                return TitleStripInputs{position,width,mode,input.panel_style()};
            },
            [](Reader& input)->Inputs {
                const auto position=input.anchor();return ScaleRulerInputs{position,input.layout()};
            },
            [](Reader& input)->Inputs {
                const auto x=input.scalar<std::int32_t>(),y=input.scalar<std::int32_t>();
                const auto step=input.scalar<u32>(),mode=input.scalar<u32>(),large=input.scalar<u32>();
                return WorldMapInputs{x,y,step,mode,large};
            },
            [](Reader& input)->Inputs {
                const auto step=input.scalar<u32>();
                const auto x=input.scalar<std::int32_t>(),y=input.scalar<std::int32_t>();
                const auto vx=input.scalar<std::int32_t>(),vy=input.scalar<std::int32_t>();
                return WorldMapMarkerInputs{step,x,y,vx,vy};
            },
            [](Reader& input)->Inputs {
                const auto step=input.scalar<u32>(),color=input.scalar<u32>();return WorldMapControlsInputs{step,color};
            },
            [](Reader& input)->Inputs {
                const auto column=input.scalar<std::int32_t>(),row=input.scalar<std::int32_t>();
                const auto color=input.scalar<u32>(),record=input.scalar<u32>(),frame=input.scalar<u32>(),shade=input.scalar<u32>();
                auto value=input.text();const auto display=static_cast<HudStatusValue>(input.scalar<u32>());
                auto current=input.text();const auto value_color=input.scalar<u32>();
                const auto amount=input.scalar<std::int32_t>(),maximum=input.scalar<std::int32_t>();
                return HudStatusCellInputs{column,row,color,record,frame,shade,std::move(value),display,
                    std::move(current),value_color,amount,maximum};
            },
            [](Reader& input)->Inputs {
                const auto layout=input.scalar<u32>(),nutrition=input.scalar<u32>(),hunger=input.scalar<u32>(),thirst=input.scalar<u32>();
                const auto vigour=input.scalar<u32>(),warmth=input.scalar<u32>(),frame=input.scalar<u32>(),shade=input.scalar<u32>();
                return HudStatusSummaryInputs{layout,nutrition,hunger,thirst,vigour,warmth,frame,shade,input.panel_style()};
            },
            [](Reader& input)->Inputs {
                const auto y=input.layout();return SkillInfoInputs{y,input.scalar<u32>()};
            },
            [](Reader& input)->Inputs { return SkillOptionsInputs{input.panel_style()}; },
            [](Reader& input)->Inputs { return SkillHelpInputs{input.panel_style()}; }
        };
        return decoders[static_cast<u32>(kind)](*this);
    }
};

void retain_input_owner(const Component& component) {
    if(component.kind==Kind::action_button)
        native_menu_model::retain(std::get<ActionButtonInputs>(component.inputs).menu);
}
void release_input_owner(const Component& component) {
    if(component.kind==Kind::action_button)
        native_menu_model::release(std::get<ActionButtonInputs>(component.inputs).menu);
}
Handle upsert(Component component) {
    retain_input_owner(component);
    const auto source=current_sources.find(component.source);
    if(source!=current_sources.end()) {
        auto& current=models.find(source->second)->second;
        if(current.references==1) {
            release_input_owner(current.component);
            current.component=std::move(component);
            return source->second;
        }
        const auto previous=source->second;
        const auto handle=next_handle++;
        models.emplace(handle,Version{1,std::move(component)});
        source->second=handle;
        release(previous);
        return handle;
    }
    const auto handle=next_handle++;
    const auto key=component.source;
    models.emplace(handle,Version{1,std::move(component)});
    current_sources.emplace(key,handle);
    return handle;
}
u32 outline(const Component& component) {
    switch(component.kind) {
    case Kind::panel:case Kind::legacy_panel:case Kind::native_heading_band:
    case Kind::native_identity_heading:case Kind::compound_hint:case Kind::title_strip:
    case Kind::scale_ruler:case Kind::hud_status_cell:case Kind::hud_status_summary:
    case Kind::skill_help:return 1;
    case Kind::button:return std::get<ButtonInputs>(component.inputs).outline;
    case Kind::paragraph:return std::get<ParagraphInputs>(component.inputs).outline;
    case Kind::centered_text:return std::get<CenteredTextInputs>(component.inputs).outline;
    case Kind::text_block:return std::get<TextBlockInputs>(component.inputs).outline;
    case Kind::statistic_label:return 0;
    case Kind::world_map:case Kind::world_map_marker:case Kind::world_map_controls:
    case Kind::skill_info:case Kind::skill_options:return 0;
    case Kind::action_button:return std::get<ActionButtonInputs>(component.inputs).style.suffix_outline;
    }
    return 0;
}
Status resolve_text(const TextSource& text,const PaintServices& services,std::vector<char>& encoded) {
    return native_text_resource::resolve_source(text,services.resolve,services.encode_original,encoded);
}

}

void initialize(std::uintptr_t image_base) {
    base=image_base;next_handle=1;models.clear();current_sources.clear();bindings.clear();
    native_component_style::initialize(image_base);
}
void push_source(u64 token,SourceKey key,const TextSource& text) { bindings.push_back({token,key,text}); }
void pop_source(u64 token) {
    bindings.erase(std::remove_if(bindings.begin(),bindings.end(),
        [token](const SourceBinding& binding){return binding.token==token;}),bindings.end());
}
const SourceBinding& source() { return bindings.back(); }
Handle upsert_panel(SourceKey source,const PanelInputs& inputs,const TextSource& text) {
    return upsert({source,Kind::panel,inputs,text,{}});
}
Handle upsert_legacy_panel(SourceKey source,const LegacyPanelInputs& inputs,const TextSource& text) {
    return upsert({source,Kind::legacy_panel,inputs,text,{}});
}
Handle upsert_button(SourceKey source,const ButtonInputs& inputs,const TextSource& text) {
    return upsert({source,Kind::button,inputs,text,{}});
}
Handle upsert_paragraph(SourceKey source,const ParagraphInputs& inputs,const ParagraphSource& paragraph) {
    return upsert({source,Kind::paragraph,inputs,native_text_resource::original_text(""),paragraph});
}
Handle upsert_centered_text(SourceKey source,const CenteredTextInputs& inputs,const TextSource& text) {
    return upsert({source,Kind::centered_text,inputs,text,{}});
}
Handle upsert_text_block(SourceKey source,const TextBlockInputs& inputs,const TextSource& text) {
    return upsert({source,Kind::text_block,inputs,text,{}});
}
Handle upsert_statistic_label(SourceKey source,const StatisticLabelInputs& inputs,const TextSource& text) {
    return upsert({source,Kind::statistic_label,inputs,text,{}});
}
Handle upsert_action_button(SourceKey source,const ActionButtonInputs& inputs,const TextSource& text) {
    return upsert({source,Kind::action_button,inputs,text,{}});
}
Handle upsert_native_heading(SourceKey source,bool identity,const NativeHeadingInputs& inputs,const TextSource& text) {
    return upsert({source,identity?Kind::native_identity_heading:Kind::native_heading_band,inputs,text,{}});
}
Handle upsert_compound_hint(SourceKey source,const CompoundHintInputs& inputs,const TextSource& text) {
    return upsert({source,Kind::compound_hint,inputs,text,{}});
}
Handle upsert_title_strip(SourceKey source,const TitleStripInputs& inputs,const TextSource& text) {
    return upsert({source,Kind::title_strip,inputs,text,{}});
}
Handle upsert_scale_ruler(SourceKey source,const ScaleRulerInputs& inputs,const TextSource& text) {
    return upsert({source,Kind::scale_ruler,inputs,text,{}});
}
Handle upsert_world_map(SourceKey source,const WorldMapInputs& inputs) {
    return upsert({source,Kind::world_map,inputs,native_text_resource::original_text(""),{}});
}
Handle upsert_world_map_marker(SourceKey source,const WorldMapMarkerInputs& inputs) {
    return upsert({source,Kind::world_map_marker,inputs,native_text_resource::original_text(""),{}});
}
Handle upsert_world_map_controls(SourceKey source,const WorldMapControlsInputs& inputs) {
    return upsert({source,Kind::world_map_controls,inputs,native_text_resource::original_text(""),{}});
}
Handle upsert_hud_status_cell(SourceKey source,const HudStatusCellInputs& inputs,const TextSource& label) {
    return upsert({source,Kind::hud_status_cell,inputs,label,{}});
}
Handle update_hud_status_text(SourceKey source,const TextSource& text,u32 color) {
    auto component=get(current(source));auto& input=std::get<HudStatusCellInputs>(component.inputs);
    input.display=HudStatusValue::text;input.current_value=text;input.value_color=color;
    return upsert(std::move(component));
}
Handle update_hud_status_bar(SourceKey source,std::int32_t amount,std::int32_t maximum) {
    auto component=get(current(source));auto& input=std::get<HudStatusCellInputs>(component.inputs);
    input.display=HudStatusValue::bar;input.amount=amount;input.maximum=maximum;
    return upsert(std::move(component));
}
Handle upsert_skill_info(SourceKey source,const SkillInfoInputs& inputs) {
    return upsert({source,Kind::skill_info,inputs,native_text_resource::original_text(""),{}});
}
Handle upsert_skill_options(SourceKey source,const SkillOptionsInputs& inputs) {
    return upsert({source,Kind::skill_options,inputs,native_text_resource::original_text(""),{}});
}
Handle upsert_skill_help(SourceKey source,const SkillHelpInputs& inputs,const ParagraphSource& paragraph) {
    return upsert({source,Kind::skill_help,inputs,native_text_resource::original_text(""),paragraph});
}
u32 menu_owner(Handle handle) {
    const auto& component=get(handle);
    return component.kind==Kind::action_button ? std::get<ActionButtonInputs>(component.inputs).menu : 0;
}
Handle snapshot(Handle handle,u32 menu) {
    auto component=get(handle);
    if(component.kind==Kind::action_button) {
        auto& input=std::get<ActionButtonInputs>(component.inputs);
        input.menu=menu;
        const auto source=input.locator==ActionLocator::native_row
            ? 0x5F4EF10+input.row_id*native_menu_model::row_stride : input.action;
        component.source.native_source=(static_cast<u64>(menu)<<32)|source;
    }
    retain_input_owner(component);
    const auto copy=next_handle++;models.emplace(copy,Version{1,std::move(component)});return copy;
}
Handle snapshot_menu_owner(Handle handle,u32 menu) {
    return snapshot(handle,menu);
}
void parse_prepared_paragraph(const ParagraphSource& source,const std::vector<std::vector<char>>& fragments) {
    using Reset=void (URWCN_CALL *)();using Parse=void (__fastcall *)(u32,const char*);
    using Grammar=void (__fastcall *)(u32,u32);using Compose=const char* (URWCN_CALL *)();
    reinterpret_cast<Reset>(base+0x1620C0)();
    const auto parse=reinterpret_cast<Parse>(base+0x162300);
    const auto grammar=reinterpret_cast<Grammar>(base+0x161E90);
    std::vector<u32> counts(fragments.size()+1);
    const auto phases=[&](std::size_t boundary) {
        for(const auto& node:source.grammar) if(node.after_fragments==boundary) {
            switch(node.operation) {
            case ParagraphOperation::grammar:grammar(counts[node.first_fragment],node.comma_count);break;
            case ParagraphOperation::count_zero:*reinterpret_cast<u32*>(base+0xA225314)=0;break;
            case ParagraphOperation::compose:reinterpret_cast<Compose>(base+0x162100)();break;
            }
        }
    };
    phases(0);
    for(std::size_t index=0;index<fragments.size();++index) {
        if(!fragments[index].empty()) parse(0,fragments[index].data());
        counts[index+1]=*reinterpret_cast<const u32*>(base+0xA225314);
        phases(index+1);
    }
}
bool prepare_paragraph_fragment(const TextSource& source,std::vector<char>& encoded) {
    if((source.component==TextComponent::skills_help_record || source.component==TextComponent::spells_help_record) &&
        encoded.size()==1 && encoded.front()==0) { encoded.clear();return false; }
    return true;
}
const Component& get(Handle handle) { return models.find(handle)->second.component; }
u32 paint_outline(Handle handle) { return outline(get(handle)); }
Handle current(SourceKey source) { return current_sources.at(source); }
void retain(Handle handle) { ++models.find(handle)->second.references; }
void release(Handle handle) {
    const auto model=models.find(handle);
    if(--model->second.references==0) {
        release_input_owner(model->second.component);models.erase(model);
    }
}
void remove(Handle handle) {
    const auto current=current_sources.find(get(handle).source);
    if(current!=current_sources.end() && current->second==handle) {
        current_sources.erase(current);release(handle);
    }
}
void remove_owner(u64 owner) {
    for(auto source=current_sources.begin();source!=current_sources.end();) {
        if(source->first.owner==owner) {
            const auto handle=source->second;source=current_sources.erase(source);release(handle);
        } else ++source;
    }
}
Status prepare(Handle handle,const PaintServices& services,PreparedText& prepared) {
    const auto& component=get(handle);
    prepared.fragments.clear();
    if(component.kind==Kind::paragraph || component.kind==Kind::skill_help) {
        for(const auto& fragment:component.paragraph.fragments) {
            prepared.fragments.emplace_back();
            auto status=resolve_text(fragment,services,prepared.fragments.back());
            if(status!=Status::ok) return status;
            if(!prepare_paragraph_fragment(fragment,prepared.fragments.back())) continue;
            status=services.paragraph_words(prepared.fragments.back());
            if(status!=Status::ok) return status;
        }
    } else {
        prepared.fragments.emplace_back();
        // An identity heading's unchanged name prefix may contain Unicode in
        // either language. Resolve its complete text under the same native
        // component scope used for measurement and immediate glyph drawing.
        const bool identity=component.kind==Kind::native_identity_heading;
        if(identity) services.enter(handle,component.kind,outline(component));
        auto status=resolve_text(component.text,services,prepared.fragments.back());
        if(identity) services.leave(handle,component.kind);
        if(status!=Status::ok) return status;
        if(component.kind==Kind::hud_status_cell) {
            prepared.fragments.emplace_back();
            const auto& input=std::get<HudStatusCellInputs>(component.inputs);
            status=resolve_text(input.value,services,prepared.fragments.back());
            if(status!=Status::ok) return status;
            if(input.display==HudStatusValue::text) {
                prepared.fragments.emplace_back();
                status=resolve_text(input.current_value,services,prepared.fragments.back());
            }
        }
        return status;
    }
    return Status::ok;
}
std::vector<std::uint8_t> save() {
    Writer output;
    output.scalar(next_handle);output.scalar(static_cast<u32>(models.size()));
    output.scalar(static_cast<u32>(current_sources.size()));
    for(const auto& [handle,version]:models) {
        output.scalar(handle);output.scalar(version.references);
        const auto& component=version.component;
        output.key(component.source);output.scalar(static_cast<u32>(component.kind));
        std::visit([&output](const auto& inputs){output.inputs(inputs);},component.inputs);
        output.text(component.text);output.scalar(static_cast<u32>(component.paragraph.fragments.size()));
        for(const auto& fragment:component.paragraph.fragments) output.text(fragment);
        output.scalar(static_cast<u32>(component.paragraph.grammar.size()));
        for(const auto& node:component.paragraph.grammar) {
            output.scalar(node.after_fragments);output.scalar(node.first_fragment);output.scalar(node.comma_count);
            output.scalar(static_cast<u32>(node.operation));
        }
    }
    for(const auto& [source,handle]:current_sources) { output.key(source);output.scalar(handle); }
    return std::move(output.bytes);
}
void restore(const void* payload) {
    Reader input{static_cast<const std::uint8_t*>(payload)};
    next_handle=input.scalar<u32>();const auto count=input.scalar<u32>(),sources=input.scalar<u32>();
    models.clear();current_sources.clear();bindings.clear();
    for(u32 i=0;i<count;++i) {
        const auto handle=input.scalar<u32>(),references=input.scalar<u32>();
        const auto source=input.key();const auto kind=static_cast<Kind>(input.scalar<u32>());
        auto inputs=input.inputs(kind);auto text=input.text();ParagraphSource paragraph;
        const auto fragments=input.scalar<u32>();
        for(u32 j=0;j<fragments;++j) paragraph.fragments.push_back(input.text());
        const auto grammar=input.scalar<u32>();
        for(u32 j=0;j<grammar;++j) {
            const auto after=input.scalar<u32>(),first=input.scalar<u32>(),commas=input.scalar<u32>();
            const auto operation=static_cast<ParagraphOperation>(input.scalar<u32>());
            paragraph.grammar.push_back({after,first,commas,operation});
        }
        models.emplace(handle,Version{references,{source,kind,std::move(inputs),std::move(text),std::move(paragraph)}});
    }
    for(u32 i=0;i<sources;++i) {
        const auto source=input.key();const auto handle=input.scalar<u32>();current_sources.emplace(source,handle);
    }
}
}
