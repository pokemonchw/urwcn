#pragma once
#include "../../sdk/host_abi.h"
#include <cstdint>

namespace urwcn::adapter::native_renderer_component_calls {
// 115AD0 mode 5 owns a section bar and centers its title within the supplied
// width. Its y,width,title,mode stack arguments are caller-cleaned.
struct SectionCall {
    u32 function,renderer;
    std::int32_t x,y,width;
    const char* title;
    u32 mode;
};
extern "C" void URWCN_CALL urwcn_renderer_section(const SectionCall*);
}
