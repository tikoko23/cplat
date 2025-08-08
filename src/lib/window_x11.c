#include <X11/Xlib.h>
#if CPLAT_WINDOW_SYSTEM & CPLAT_WINDOW_SYSTEM_X11

#include "cplat.h"
#include "cplat_private.h"

CPLATDEF CplatWindow *_cplat_window_create_x11(CplatContext *ctx, const CplatWindowOptions *opt) {
    _CplatContext_X11 *X = ctx->generic_data;

    if (X->used_window_count >= X->max_window_count - 1) {
        _cplat_fmt_error(ctx, CPLAT_STATUS_LIMIT, 0, "Exceeded maximum window count of $[c|%zu]", X->max_window_count);
        return NULL;
    }

    if (opt->monitor >= ScreenCount(X->display)) {
        _cplat_fmt_error(ctx, CPLAT_STATUS_INVALID_MONITOR, 0, "Monitor '$[u64]' is not valid", opt->monitor);
        return NULL;
    }

    Screen *screen = ScreenOfDisplay(X->display, opt->monitor);
    Window parent = opt->parent
                  ? ((_CplatWindow_X11 *)opt->parent->generic_data)->x_window
                  : RootWindowOfScreen(screen);

    CplatVector2 position = opt->flags & CPLAT_WINDOW_AUTO_POSITION
                          ? (CplatVector2) { 50, 50 }
                          : opt->position;

    Window window = XCreateSimpleWindow(
        X->display,
        parent,
        (int)position.x, (int)position.y,
        (int)opt->size.x, (int)opt->size.y,
        1,
        XBlackPixelOfScreen(screen),
        XWhitePixelOfScreen(screen)
    );

    _CplatWindow_X11 *this = &X->windows[X->used_window_count++];

    *this = (_CplatWindow_X11) {
        .x_screen = screen,
        .x_window = window,
        .cplat = {
            .title = tstrNewFromView(opt->title),
            .position = position,
            .size = opt->size,
            .parent = opt->parent,
            .monitor = opt->monitor,
            .context = ctx,
            .generic_data = this,
        },
    };

    XMapWindow(X->display, window);
    XStoreName(X->display, window, this->cplat.title.data);
    _cplat_window_set_position_x11(&this->cplat, this->cplat.position);

    return &this->cplat;
}

CPLATDEF void _cplat_window_destroy_x11(CplatWindow *window) {
    _CplatWindow_X11 *xw = window->generic_data;
    _CplatContext_X11 *X = window->context->generic_data;

    XDestroyWindow(X->display, xw->x_window);

    size_t index = xw - X->windows;
}

CPLATDEF void *_cplat_window_get_native_handle_x11(const CplatWindow *window) {
    _CplatWindow_X11 *xw = window->generic_data;
    return &xw->x_window;
}

CPLATDEF void _cplat_window_set_monitor_x11(CplatWindow *window, CplatMonitor monitor) {
    return;
}

CPLATDEF void _cplat_window_set_title_x11(CplatWindow *window, TStringView title) {
    _CplatWindow_X11 *xw = window->generic_data;
    _CplatContext_X11 *X = window->context->generic_data;

    TString str = tstrNewFromView(title);
    XStoreName(X->display, xw->x_window, str.data);
    tstrFree(&str);
}

CPLATDEF void _cplat_window_set_position_x11(CplatWindow *window, CplatVector2 position) {
    _CplatWindow_X11 *xw = window->generic_data;
    _CplatContext_X11 *X = window->context->generic_data;

    XMoveWindow(X->display, xw->x_window, position.x, position.y);
    XFlush(X->display);
}

CPLATDEF void _cplat_window_set_size_x11(CplatWindow *window, CplatVector2 size) {
    _CplatWindow_X11 *xw = window->generic_data;
    _CplatContext_X11 *X = window->context->generic_data;

    XMoveResizeWindow(X->display, xw->x_window, window->position.x, window->position.y, size.x, size.y);
    XFlush(X->display);
}

#endif
