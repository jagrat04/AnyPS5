#include "prx/libSceNKWebKit/include/MimeExports.hpp"
#include "prx/libSceNKWebKit/include/WebKitValueExports.hpp"
#include "prx/libSceNKWebKit/include/WtfExports.hpp"
#include "prx/libSceNKWebKit/src/Configuration.hpp"
#include "prx/libSceNKWebKit/src/Types.hpp"

extern "C" {

void APS5_VABI WKContextSetDomainRelaxationForbiddenForURLScheme(const void* contextRef, const void* urlSchemeRef) {
    NKWebKit::Cast<NKWebKit::ProcessPool>(contextRef, __func__);
    const auto* scheme = NKWebKit::Cast<NKWebKit::String>(urlSchemeRef, __func__);
    auto utf8 = scheme->Utf8();
    auto wtfScheme = _ZN3WTF6String8fromUTF8EPKhm(reinterpret_cast<const unsigned char*>(utf8.data()), utf8.size());
    _ZN7WebCore20LegacySchemeRegistry40setDomainRelaxationForbiddenForURLSchemeEbRKN3WTF6StringE(true, wtfScheme);
}

}
