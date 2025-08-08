#include "cplat_private.h"

CPLATDEF CplatMonitor cplat_monitor_default(const CplatContext *ctx) {
    CPLAT_BACKEND_PICKER(ctx, _cplat_monitor_default, ctx);
    return -1;
}
