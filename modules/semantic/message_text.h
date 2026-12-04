#pragma once
#include "sdk/host_abi.h"
#include "sdk/text_services.h"
#include <string>

std::string message_value_key(const char* domain,const char* original);
urwcn::Status translate_message(const urwcn::HostApi*,const urwcn::TextRequest&,
                              void*,urwcn::u32*);
