#pragma once
#include "text_services.h"
#include <string>

namespace urwcn::message_catalog {
inline std::string identity(const char* value) {
    constexpr char digits[]="0123456789abcdef";
    std::string output;
    for(auto* p=reinterpret_cast<const unsigned char*>(value);*p;++p) {
        output+=digits[*p>>4];output+=digits[*p&15];
    }
    return output;
}

inline std::string value_key(const char* domain,const char* original) {
    return "message.value."+std::string(domain)+"."+identity(original);
}

inline std::string key(const TextRequest& request) {
    switch(request.component) {
    case TextComponent::message_literal:
        return "message.literal."+identity(request.original);
    case TextComponent::message_template: {
        const std::string name=request.value;
        if(name.compare(0,7,"format.")==0) return "message."+name;
        // 560CB0 separates KEY from the already-selected :selector.
        return "message.template."+name.substr(0,name.find(':'))+"."+identity(request.original);
    }
    case TextComponent::message_value:return value_key(request.value,request.original);
    case TextComponent::message_continue:return "message.continue";
    case TextComponent::message_more:return "message.more";
    default:return {};
    }
}
}
