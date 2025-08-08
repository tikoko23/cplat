#if CPLAT_WINDOW_SYSTEM & CPLAT_WINDOW_SYSTEM_X11

#include <math.h>
#include <stdint.h>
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

    CplatVector2u resolution = cplat_monitor_size(ctx, cplat_window_get_monitor(window));
    uint32_t refresh_rate = cplat_monitor_refresh_rate(ctx, cplat_window_get_monitor(window));
    tPrintFmtL("Resolution: $[u32]x$[u32]\nRefresh rate: $[u32]\n", (uint32_t)resolution.x, (uint32_t)resolution.y, refresh_rate);

    resolution.x -= cplat_window_get_size(window).x;
    resolution.y -= cplat_window_get_size(window).y + 100.0f;

    float timespan = 8.0f;
    float y_scale = resolution.y / 2.0f;
    float periods = 4.0f;

    for (float px = 0; px <= resolution.x; px += (resolution.x / (timespan * refresh_rate))) {
        float y = sinf(periods * 2.0f * M_PI * px / resolution.x) * y_scale + y_scale;

        cplat_window_set_position(window, (CplatVector2i) { px, y });
        nanosleep(&(struct timespec) { .tv_nsec = 1.0f / refresh_rate * 1e9 }, NULL);
    }

    cplat_window_destroy(window);
    cplat_context_destroy(ctx);
    return 0;
}

#else

#include <stdio.h>

int main() {
    fprintf(stderr, "Only an X11 example is available as of now\n");
    return 1;
}
#endif
