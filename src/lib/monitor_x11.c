#if CPLAT_WINDOW_SYSTEM & CPLAT_WINDOW_SYSTEM_X11

#include "cplat_private.h"

CPLATDEF CplatMonitor _cplat_monitor_default_x11(const CplatContext *ctx) {
    _CplatContext_X11 *X = ctx->generic_data;
    return DefaultScreen(X->display);
}

#endif
