#include "prx/libc/include/general/VabiMacros.hpp"
#include "prx/libSceNKWebKit/include/MimeExports.hpp"
#include "prx/libSceNKWebKit/include/WebKitConfigExports.hpp"
#include "prx/libSceNKWebKit/include/WebKitValueExports.hpp"
#include "prx/libSceNKWebKit/include/WtfExports.hpp"
#include "prx/libSceNKWebKit/src/Configuration.hpp"
#include "prx/libSceNKWebKit/src/Types.hpp"

#include <cstdio>
#include <cstdlib>
#include <stdexcept>

static void Check(bool value, int line) {
    if (!value) {
        std::fprintf(stderr, "check failed at line %d\n", line);
        std::abort();
    }
}
#define Require(value) Check((value), __LINE__)

template<typename Fn>
static void RequireThrows(Fn&& fn) {
    bool threw = false;
    try {
        fn();
    } catch (const std::invalid_argument&) {
        threw = true;
    }
    Require(threw);
}

int main() {
    const void* contextRef = WKContextCreate();
    Require(contextRef != nullptr);

    const void* schemeA = WKStringCreateWithUTF8CString("custom-relax-a");
    const void* schemeB = WKStringCreateWithUTF8CString("CUSTOM-RELAX-B");
    const void* invalidTypeObj = WKContextConfigurationCreate();

    Require(!NKWebKit::IsDomainRelaxationForbiddenForURLScheme("custom-relax-a"));
    Require(!NKWebKit::IsDomainRelaxationForbiddenForURLScheme("custom-relax-b"));

    WKContextSetDomainRelaxationForbiddenForURLScheme(contextRef, schemeA);
    Require(NKWebKit::IsDomainRelaxationForbiddenForURLScheme("custom-relax-a"));
    Require(NKWebKit::IsDomainRelaxationForbiddenForURLScheme("CUSTOM-RELAX-A"));
    Require(!NKWebKit::IsDomainRelaxationForbiddenForURLScheme("custom-relax-b"));

    WKContextSetDomainRelaxationForbiddenForURLScheme(contextRef, schemeA);
    Require(NKWebKit::IsDomainRelaxationForbiddenForURLScheme("custom-relax-a"));

    WKContextSetDomainRelaxationForbiddenForURLScheme(contextRef, schemeB);
    Require(NKWebKit::IsDomainRelaxationForbiddenForURLScheme("custom-relax-b"));
    Require(NKWebKit::IsDomainRelaxationForbiddenForURLScheme("CUSTOM-RELAX-B"));

    RequireThrows([&] { WKContextSetDomainRelaxationForbiddenForURLScheme(nullptr, schemeA); });
    RequireThrows([&] { WKContextSetDomainRelaxationForbiddenForURLScheme(contextRef, nullptr); });
    RequireThrows([&] { WKContextSetDomainRelaxationForbiddenForURLScheme(contextRef, invalidTypeObj); });

    auto wtfSchemeA = _ZN3WTF6String8fromUTF8EPKhm(reinterpret_cast<const unsigned char*>("custom-relax-a"), 14);
    _ZN7WebCore20LegacySchemeRegistry40setDomainRelaxationForbiddenForURLSchemeEbRKN3WTF6StringE(false, wtfSchemeA);
    Require(!NKWebKit::IsDomainRelaxationForbiddenForURLScheme("custom-relax-a"));

    auto wtfSchemeB = _ZN3WTF6String8fromUTF8EPKhm(reinterpret_cast<const unsigned char*>("custom-relax-b"), 14);
    _ZN7WebCore20LegacySchemeRegistry40setDomainRelaxationForbiddenForURLSchemeEbRKN3WTF6StringE(false, wtfSchemeB);
    Require(!NKWebKit::IsDomainRelaxationForbiddenForURLScheme("custom-relax-b"));

    WKRelease(contextRef);
    WKRelease(invalidTypeObj);
    WKRelease(schemeA);
    WKRelease(schemeB);

    return 0;
}
