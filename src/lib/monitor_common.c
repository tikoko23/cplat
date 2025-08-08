#include "cplat.h"
#include "cplat_private.h"

CPLATDEF CplatMonitor cplat_monitor_default(const CplatContext *ctx) {
    CPLAT_BACKEND_PICKER(ctx, _cplat_monitor_default, ctx);
    return -1;
}

CPLATDEF size_t cplat_monitor_count(const CplatContext *ctx) {
    CPLAT_BACKEND_PICKER(ctx, _cplat_monitor_count, ctx);
    return 0;
}

CPLATDEF CplatMonitor cplat_monitor_get_nth(const CplatContext *ctx, size_t n) {
    CPLAT_BACKEND_PICKER(ctx, _cplat_monitor_get_nth, ctx, n);

    return CPLAT_MONITOR_INVALID;
}

CPLATDEF CplatVector2u cplat_monitor_size(const CplatContext *ctx, CplatMonitor monitor) {
    CPLAT_BACKEND_PICKER(ctx, _cplat_monitor_size, ctx, monitor);
    return (CplatVector2u) { 0 };
}

CPLATDEF unsigned int cplat_monitor_refresh_rate(const CplatContext *ctx, CplatMonitor monitor) {
    CPLAT_BACKEND_PICKER(ctx, _cplat_monitor_refresh_rate, ctx, monitor);
    return 0;
}

CPLATDEF void *cplat_monitor_get_native_handle(const CplatContext *ctx, CplatMonitor monitor) {
    CPLAT_BACKEND_PICKER(ctx, _cplat_monitor_get_native_handle, ctx, monitor);
    return NULL;
}
