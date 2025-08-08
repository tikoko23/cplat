#ifndef __CPLAT_PRIVATE_H
#define __CPLAT_PRIVATE_H

#include <stdint.h>

#include "cplat.h"

#define CPLAT_STRUCT_ALGINMENT 8
#define CPLAT_DEFAULT_WINDOW_COUNT 32

#ifndef CPLAT_GET_DEFAULT
#  define CPLAT_GET_DEFAULT(exp, _default) ((exp) ? (exp) : (_default))
#endif

#if CPLAT_WINDOW_SYSTEM & CPLAT_WINDOW_SYSTEM_X11
#  define CPLAT_WS_X11_CASE(name, ...)      \
    case CPLAT_PLATFORM_X11:                \
        return name ## _x11(__VA_ARGS__);   \

#  define CPLAT_WS_X11_CASE_VOID(name, ...) \
    case CPLAT_PLATFORM_X11:                \
        name ## _x11(__VA_ARGS__);          \
        return;                             \

#else
#  define CPLAT_WS_X11_CASE(...)
#  define CPLAT_WS_X11_CASE_VOID(...)
#endif

#define CPLAT_BACKEND_PICKER(context, fn_name, ...)             \
    switch (context->platform) {                                \
        CPLAT_WS_X11_CASE(fn_name, __VA_ARGS__)                 \
    default:                                                    \
        break;                                                  \
    }                                                           \

#define CPLAT_BACKEND_PICKER_VOID(context, fn_name, ...)        \
    switch (context->platform) {                                \
        CPLAT_WS_X11_CASE_VOID(fn_name, __VA_ARGS__)            \
    default:                                                    \
        break;                                                  \
    }                                                           \


struct CplatContext {
    CplatContextPlatform platform;
    CplatError error;

    void *generic_data;
};

struct CplatWindow {
    TString title;
    CplatMonitor monitor;
    CplatVector2i position;
    CplatVector2u size;
    CplatWindow *parent;
    CplatContext *context;
    void *generic_data;
};

CPLATDEF void _cplat_set_error(CplatContext *_Nullable context, CplatError err);
CPLATDEF void _cplat_fmt_error(CplatContext *_Nullable context, CplatStatus status, int code, const char *fmt, ...);
CPLATDEF void _cplat_set_error_str(CplatContext *_Nullable context, CplatStatus status, int code, const char *text);
CPLATDEF uint64_t _cplat_align(uint64_t n, uint64_t k);

#ifndef __CPLAT_PRIVATE_X11_H
#  include "cplat_private_x11.h"
#endif

#endif
