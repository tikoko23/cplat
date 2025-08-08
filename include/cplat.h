#ifndef __CPLAT_H
#define __CPLAT_H

#include <stdint.h>

#include "ctl/str.h"

#ifndef CPLATDEF
#  define CPLATDEF extern
#endif

#ifndef CPLAT_DEFINE_OPAQUE_TYPE
#  define CPLAT_DEFINE_OPAQUE_TYPE(name) typedef struct name name
#endif

#define CPLAT_BIT(n) (1ULL << (n))

#ifdef __clang__
#  define CPLAT_HAS_NULLABLE
#endif

#if !defined(CPLAT_HAS_NULLABLE) || defined(CPLAT_NO_NULLABLE_ANNOTATION)
#  define _Nullable
#endif

CPLAT_DEFINE_OPAQUE_TYPE(CplatContext);
CPLAT_DEFINE_OPAQUE_TYPE(CplatWindow);

#define CPLAT_MONITOR_INVALID ((CplatMonitor)-1)

typedef uint64_t CplatMonitor;

typedef enum {
    CPLAT_STATUS_OK = 0,
    CPLAT_STATUS_NO_MEM,
    CPLAT_STATUS_LIMIT,
    CPLAT_STATUS_INVALID_MONITOR,
    CPLAT_STATUS_UNSUPPORTED,
    CPLAT_STATUS_WINDOW_BACKEND,
} CplatStatus;

typedef struct {
    TString message;
    CplatStatus status;
    int code;
} CplatError;

typedef enum {
    CPLAT_PLATFORM_DEFAULT = 0,
    CPLAT_PLATFORM_X11,
} CplatContextPlatform;

typedef struct {
    union {
        struct {
            const char *display_name;
        } x11;

        uint8_t _pad[256];
    };

    struct {
        size_t max_window_count;
    } shared;
} CplatContextOptions;

typedef struct {
    float x;
    float y;
} CplatVector2f;

typedef struct {
    int32_t x;
    int32_t y;
} CplatVector2i;

typedef struct {
    uint32_t x;
    uint32_t y;
} CplatVector2u;

typedef enum {
    CPLAT_WINDOW_AUTO_POSITION = CPLAT_BIT(0),
} CplatWindowFlags;

typedef struct {
    TStringView title;
    CplatVector2i position;
    CplatVector2u size;

    CplatMonitor monitor;
    CplatWindow *parent;

    uint64_t flags;
    void *generic_options;
} CplatWindowOptions;

CPLATDEF const CplatError *cplat_get_global_error(void);

CPLATDEF CplatContext  *cplat_context_create(CplatContextPlatform platform, const CplatContextOptions *_Nullable opt);
CPLATDEF void           cplat_context_destroy(CplatContext *_Nullable ctx);
CPLATDEF void          *cplat_context_get_native_handle(const CplatContext *ctx);

CPLATDEF const CplatError *cplat_context_get_error(const CplatContext *ctx);

CPLATDEF CplatMonitor   cplat_monitor_default(const CplatContext *ctx);
CPLATDEF size_t         cplat_monitor_count(const CplatContext *ctx);
CPLATDEF CplatMonitor   cplat_monitor_get_nth(const CplatContext *ctx, size_t n);
CPLATDEF CplatVector2u  cplat_monitor_size(const CplatContext *ctx, CplatMonitor monitor);
CPLATDEF unsigned int   cplat_monitor_refresh_rate(const CplatContext *ctx, CplatMonitor monitor);
CPLATDEF void          *cplat_monitor_get_native_handle(const CplatContext *ctx, CplatMonitor monitor);

CPLATDEF CplatWindow   *cplat_window_create(CplatContext *ctx, const CplatWindowOptions *opt);
CPLATDEF void           cplat_window_destroy(CplatWindow *_Nullable window);

CPLATDEF CplatContext  *cplat_window_get_context(const CplatWindow *window);
CPLATDEF CplatMonitor   cplat_window_get_monitor(const CplatWindow *window);
CPLATDEF TStringView    cplat_window_get_title(const CplatWindow *window);
CPLATDEF CplatVector2i  cplat_window_get_position(const CplatWindow *window);
CPLATDEF CplatVector2u  cplat_window_get_size(const CplatWindow *window);
CPLATDEF void          *cplat_window_get_native_handle(const CplatWindow *window);

CPLATDEF void           cplat_window_set_monitor(CplatWindow *window, CplatMonitor monitor);
CPLATDEF void           cplat_window_set_title(CplatWindow *window, TStringView title);
CPLATDEF void           cplat_window_set_position(CplatWindow *window, CplatVector2i position);
CPLATDEF void           cplat_window_set_size(CplatWindow *window, CplatVector2u size);

CPLATDEF CplatVector2i  cplat_window_cursor_position(const CplatWindow *window);

#endif
