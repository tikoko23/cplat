#include "cplat.h"
#include "cplat_private.h"

CPLATDEF CplatWindow *cplat_window_create(CplatContext *context, const CplatWindowOptions *opt) {
    CPLAT_BACKEND_PICKER(context, _cplat_window_create, context, opt);

    return NULL;
}

CPLATDEF void cplat_window_destroy(CplatWindow *window) {
    tstrFree(&window->title);

    CPLAT_BACKEND_PICKER_VOID(window->context, _cplat_window_destroy, window); 
}

CPLATDEF CplatContext *cplat_window_get_context(const CplatWindow *window) {
    return window->context;
}

CPLATDEF CplatMonitor cplat_window_get_monitor(const CplatWindow *window) {
    return window->monitor;
}

CPLATDEF TStringView cplat_window_get_title(const CplatWindow *window) {
    return tsvNewFromStr(&window->title);
}

CPLATDEF CplatVector2i cplat_window_get_position(const CplatWindow *window) {
    return window->position;
}

CPLATDEF CplatVector2u cplat_window_get_size(const CplatWindow *window) {
    return window->size;
}

CPLATDEF void cplat_window_set_monitor(CplatWindow *window, CplatMonitor monitor) {
    CPLAT_BACKEND_PICKER_VOID(window->context, _cplat_window_set_monitor, window, monitor);
}

CPLATDEF void cplat_window_set_title(CplatWindow *window, TStringView title) {
    CPLAT_BACKEND_PICKER_VOID(window->context, _cplat_window_set_title, window, title);
}

CPLATDEF void cplat_window_set_position(CplatWindow *window, CplatVector2i position) {
    CPLAT_BACKEND_PICKER_VOID(window->context, _cplat_window_set_position, window, position);
}

CPLATDEF void cplat_window_set_size(CplatWindow *window, CplatVector2u size) {
    CPLAT_BACKEND_PICKER_VOID(window->context, _cplat_window_set_size, window, size);
}

CPLATDEF void *cplat_window_get_native_handle(const CplatWindow *window) {
    CPLAT_BACKEND_PICKER(window->context, _cplat_window_get_native_handle, window);

    return NULL;
}
