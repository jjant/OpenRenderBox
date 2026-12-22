//
//  ORBBase.h
//  OpenRenderBox

#pragma once

#if DEBUG
#define ORB_ASSERTION
#else
#undef ORB_ASSERTION
#endif

#if __has_attribute(cold)
#define __cold          __attribute__((__cold__))
#else
#define __cold
#endif

#if __has_attribute(noreturn)
#define __dead2         __attribute__((__noreturn__))
#else
#define __dead2
#endif

#if defined(__cplusplus)
#define ORB_NOEXCEPT noexcept
#else
#define ORB_NOEXCEPT
#endif

#if defined(__GNUC__)
#define ORB_INLINE __inline__ __attribute__((always_inline))
#elif defined(__cplusplus)
#define ORB_INLINE inline
#else
#define ORB_INLINE
#endif

#if defined(__cplusplus)
#define ORB_CONSTEXPR constexpr
#else
#define ORB_CONSTEXPR
#endif

#if __has_attribute(noescape)
#define ORB_NOESCAPE __attribute__((noescape))
#else
#define ORB_NOESCAPE
#endif

#include <OpenRenderBox/ORBTargetConditionals.h>
#if !ORB_TARGET_OS_WASI
#include <CoreFoundation/CoreFoundation.h>
#endif
#include <stdint.h>
#include <stdbool.h>
#include <OpenRenderBox/ORBSwiftSupport.h>

#if !ORB_TARGET_OS_WASI

// TODO: Define ORB_ENUM, ORB_OPTIONS, and related macros directly instead of
// forwarding to CF_* so behavior does not depend on platform CoreFoundation headers.
#define ORB_ENUM CF_ENUM
#define ORB_CLOSED_ENUM CF_CLOSED_ENUM
// On Darwin, ClangImporter only recognizes the C++ anonymous-enum OptionSet
// expansion when it originates from a macro literally named `CF_OPTIONS` or
// `NS_OPTIONS`, so Darwin must forward `ORB_OPTIONS` to `CF_OPTIONS`.
// On non-Darwin platforms, swift-corelibs-foundation expands `CF_OPTIONS` to
// `_type _name; enum ... : _type` in C++ mode, which imports `_name` as a raw
// integer typealias under `.interoperabilityMode(.Cxx)` and breaks cross-module
// deserialization with non-C++-interop Swift targets; use the named `flag_enum`
// form there so C and C++ modes import the same OptionSet type.
#if !ORB_TARGET_OS_DARWIN && (__cplusplus) && __CF_ENUM_FIXED_IS_AVAILABLE
#define ORB_OPTIONS(_type, _name) int __ORB_OPTIONS_ ## _name; enum __CF_OPTIONS_ATTRIBUTES _name : _type; typedef enum _name _name; enum _name : _type
#else
#define ORB_OPTIONS CF_OPTIONS
#endif
#define ORB_EXTERN_C_BEGIN CF_EXTERN_C_BEGIN
#define ORB_EXTERN_C_END CF_EXTERN_C_END
#define ORB_ASSUME_NONNULL_BEGIN CF_ASSUME_NONNULL_BEGIN
#define ORB_ASSUME_NONNULL_END CF_ASSUME_NONNULL_END
#define ORB_IMPLICIT_BRIDGING_ENABLED CF_IMPLICIT_BRIDGING_ENABLED
#define ORB_IMPLICIT_BRIDGING_DISABLED CF_IMPLICIT_BRIDGING_DISABLED
#define ORB_EXPORT CF_EXPORT
#define ORB_BRIDGED_TYPE CF_BRIDGED_TYPE

#else

#if __has_attribute(enum_extensibility)
#define ORB_ENUM_ATTRIBUTES __attribute__((enum_extensibility(open)))
#define ORB_CLOSED_ENUM_ATTRIBUTES __attribute__((enum_extensibility(closed)))
#define ORB_OPTIONS_ATTRIBUTES __attribute__((flag_enum, enum_extensibility(open)))
#else
#define ORB_ENUM_ATTRIBUTES
#define ORB_CLOSED_ENUM_ATTRIBUTES
#define ORB_OPTIONS_ATTRIBUTES
#endif

// The Swift Clang importer needs named fixed enums to preserve members and
// raw values. C++ options remain integers so bitwise operations work directly.
#if (__cplusplus && __cplusplus >= 201103L && \
     (__has_extension(cxx_strong_enums) || __has_feature(objc_fixed_enum))) || \
    (!__cplusplus && (__has_feature(objc_fixed_enum) || __has_extension(cxx_fixed_enum)))
#define ORB_ENUM(_type, _name) \
    _Pragma("clang diagnostic push") \
    _Pragma("clang diagnostic ignored \"-Welaborated-enum-base\"") \
    enum ORB_ENUM_ATTRIBUTES _name : _type _name; enum _name : _type \
    _Pragma("clang diagnostic pop")
#define ORB_CLOSED_ENUM(_type, _name) \
    _Pragma("clang diagnostic push") \
    _Pragma("clang diagnostic ignored \"-Welaborated-enum-base\"") \
    enum ORB_CLOSED_ENUM_ATTRIBUTES _name : _type _name; enum _name : _type \
    _Pragma("clang diagnostic pop")
#if defined(__cplusplus)
#define ORB_OPTIONS(_type, _name) \
    __attribute__((availability(swift, unavailable))) _type _name; enum ORB_OPTIONS_ATTRIBUTES : _name
#else
#define ORB_OPTIONS(_type, _name) \
    _Pragma("clang diagnostic push") \
    _Pragma("clang diagnostic ignored \"-Welaborated-enum-base\"") \
    enum ORB_OPTIONS_ATTRIBUTES _name : _type _name; enum _name : _type \
    _Pragma("clang diagnostic pop")
#endif
#else
#define ORB_ENUM(_type, _name) _type _name; enum
#define ORB_CLOSED_ENUM(_type, _name) _type _name; enum
#define ORB_OPTIONS(_type, _name) _type _name; enum
#endif

#if defined(__cplusplus)
#define ORB_EXTERN_C_BEGIN extern "C" {
#define ORB_EXTERN_C_END }
#else
#define ORB_EXTERN_C_BEGIN
#define ORB_EXTERN_C_END
#endif

#if __has_feature(assume_nonnull)
#define ORB_ASSUME_NONNULL_BEGIN _Pragma("clang assume_nonnull begin")
#define ORB_ASSUME_NONNULL_END _Pragma("clang assume_nonnull end")
#else
#define ORB_ASSUME_NONNULL_BEGIN
#define ORB_ASSUME_NONNULL_END
#endif

#define ORB_IMPLICIT_BRIDGING_ENABLED
#define ORB_IMPLICIT_BRIDGING_DISABLED
#define ORB_EXPORT extern __attribute__((visibility("default")))
#define ORB_BRIDGED_TYPE(_type)

#endif /* !ORB_TARGET_OS_WASI */

#if ORB_TARGET_OS_DARWIN && __OBJC__
#define ORB_OBJC_FOUNDATION 1
#else
#define ORB_OBJC_FOUNDATION 0
#endif /* TARGET_OS_DARWIN && __OBJC__ */
