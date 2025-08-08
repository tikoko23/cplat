#if CPLAT_WINDOW_SYSTEM & CPLAT_WINDOW_SYSTEM_X11

#include <X11/extensions/Xrandr.h>

#include "cplat.h"
#include "cplat_private.h"

CPLATDEF CplatMonitor _cplat_monitor_default_x11(const CplatContext *ctx) {
    _CplatContext_X11 *X = ctx->generic_data;
    return DefaultScreen(X->display);
}

CPLATDEF size_t _cplat_monitor_count_x11(const CplatContext *ctx) {
    _CplatContext_X11 *X = ctx->generic_data;
    return ScreenCount(X->display);
}

CPLATDEF CplatMonitor _cplat_monitor_get_nth_x11(const CplatContext *ctx, size_t n) {
    _CplatContext_X11 *X = ctx->generic_data;
    if (n >= _cplat_monitor_count_x11(ctx)) {
        return CPLAT_MONITOR_INVALID;
    }

    return n;
}

CPLATDEF CplatVector2u _cplat_monitor_size_x11(const CplatContext *ctx, CplatMonitor monitor) {
    _CplatContext_X11 *X = ctx->generic_data;
    Window root = RootWindow(X->display, monitor);

    int n_sizes;
    XRRScreenSize *xrrs = XRRSizes(X->display, monitor, &n_sizes);
    XRRScreenConfiguration *cfg = XRRGetScreenInfo(X->display, root);
    SizeID id = XRRConfigCurrentConfiguration(cfg, &(Rotation) { 0 });

    CplatVector2u size = {
        xrrs[id].width,
        xrrs[id].height,
    };

    XRRFreeScreenConfigInfo(cfg);

    return size;
}

CPLATDEF unsigned int _cplat_monitor_refresh_rate_x11(const CplatContext *ctx, CplatMonitor monitor) {
    _CplatContext_X11 *X = ctx->generic_data;
    Window root = RootWindow(X->display, monitor);

    int n_sizes;
    XRRScreenSize *xrrs = XRRSizes(X->display, monitor, &n_sizes);
    XRRScreenConfiguration *cfg = XRRGetScreenInfo(X->display, root);
    short rate = XRRConfigCurrentRate(cfg);

    XRRFreeScreenConfigInfo(cfg);

    return rate;
}

CPLATDEF void *_cplat_monitor_get_native_handle_x11(const CplatContext *ctx, CplatMonitor monitor) {
    _CplatContext_X11 *X = ctx->generic_data;

    if (monitor >= _cplat_monitor_count_x11(ctx)) {
        return NULL;
    }

    return ScreenOfDisplay(X->display, monitor);
}

#endif
