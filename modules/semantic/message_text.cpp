#include "message_text.h"
#include "sdk/message_catalog_key.h"

std::string message_value_key(const char* domain,const char* original) {
    return urwcn::message_catalog::value_key(domain,original);
}

urwcn::Status translate_message(const urwcn::HostApi* host,const urwcn::TextRequest& request,
                              void* output,urwcn::u32* capacity) {
    using namespace urwcn;
    const auto key=message_catalog::key(request);
    if(key.empty()) return Status::invalid;
    const CatalogRequest lookup{key.c_str()};
    return host->invoke(ModuleId::catalog,catalog_op::lookup,&lookup,sizeof(lookup),output,capacity);
}
