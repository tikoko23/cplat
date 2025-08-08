#include <time.h>

#include "cplat.h"
#include "ctl/format.h"

int main(void) {
    tFmtInitialise();

    CplatContext *ctx = cplat_context_create(CPLAT_PLATFORM_X11, NULL);
    if (!ctx) {
        const CplatError *error;
        if ((error = cplat_get_global_error())) {
            tErrFmtL("cplat_context_create: $[s]\n", &error->message);
        }

        return 1;
    }

    CplatWindow *window = cplat_window_create(ctx, &(CplatWindowOptions) {
        .parent = NULL,
        .title = tsvNewFromL("hello x11"),
        .monitor = cplat_monitor_default(ctx),
        .size = { 400, 400 },
        .flags = CPLAT_WINDOW_AUTO_POSITION,
    });

    if (!window) {
        const CplatError *error;
        if ((error = cplat_context_get_error(ctx))) {
            tErrFmtL("cplat_window_create: $[s]\n", &error->message);
        }

        cplat_context_destroy(ctx);
        return 1;
    }

    nanosleep(&(struct timespec) { .tv_sec = 3 }, NULL);

    cplat_window_destroy(window);
    cplat_context_destroy(ctx);
    return 0;
}
