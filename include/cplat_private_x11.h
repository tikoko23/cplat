#if !defined(__CPLAT_PRIVATE_X11_H) && (CPLAT_WINDOW_SYSTEM & CPLAT_WINDOW_SYSTEM_X11)
#define __CPLAT_PRIVATE_X11_H

#include <X11/Xlib.h>

#include "cplat_private.h"

typedef struct {
    CplatWindow cplat;

    Window x_window;
    Screen *x_screen;
} _CplatWindow_X11;

typedef struct {
    Display *display;

    size_t max_window_count;
    size_t used_window_count;
    _CplatWindow_X11 windows[];
} _CplatContext_X11;

CPLATDEF CplatContext  *_cplat_context_create_x11(const CplatContextOptions *_Nullable opt);
CPLATDEF void           _cplat_context_destroy_x11(CplatContext *_Nullable context);
CPLATDEF void          *_cplat_context_get_native_handle_x11(const CplatContext *context);

CPLATDEF CplatMonitor   _cplat_monitor_default_x11(const CplatContext *ctx);
CPLATDEF size_t         _cplat_monitor_count_x11(const CplatContext *ctx);
CPLATDEF CplatMonitor   _cplat_monitor_get_nth_x11(const CplatContext *ctx, size_t n);
CPLATDEF CplatVector2u  _cplat_monitor_size_x11(const CplatContext *ctx, CplatMonitor monitor);
CPLATDEF unsigned int   _cplat_monitor_refresh_rate_x11(const CplatContext *ctx, CplatMonitor monitor);
CPLATDEF void          *_cplat_monitor_get_native_handle_x11(const CplatContext *ctx, CplatMonitor monitor);

CPLATDEF CplatWindow   *_cplat_window_create_x11(CplatContext *ctx, const CplatWindowOptions *opt);
CPLATDEF void           _cplat_window_destroy_x11(CplatWindow *window);
CPLATDEF void          *_cplat_window_get_native_handle_x11(const CplatWindow *window);

CPLATDEF void           _cplat_window_set_monitor_x11(CplatWindow *window, CplatMonitor monitor);
CPLATDEF void           _cplat_window_set_title_x11(CplatWindow *window, TStringView title);
CPLATDEF void           _cplat_window_set_position_x11(CplatWindow *window, CplatVector2i position);
CPLATDEF void           _cplat_window_set_size_x11(CplatWindow *window, CplatVector2u size);

#endif
