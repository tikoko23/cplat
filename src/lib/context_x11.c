#include <stdint.h>
#if CPLAT_WINDOW_SYSTEM & CPLAT_WINDOW_SYSTEM_X11

#include <stdlib.h>
#include <string.h>

#include <X11/Xlib.h>

#include "cplat.h"
#include "cplat_private.h"

static bool init_x11(CplatContext *context, const CplatContextOptions *opt) {
    _CplatContext_X11 *X = context->generic_data;
    X->display = XOpenDisplay(opt->x11.display_name);

    if (!X->display) {
        _cplat_fmt_error(
            NULL,
            CPLAT_STATUS_WINDOW_BACKEND, 0, 
            "Failed to open display '$[cstr]'", XDisplayName(opt->x11.display_name)
        );

        return false;
    }

    return true;
}

CPLATDEF CplatContext *_cplat_context_create_x11(const CplatContextOptions *_Nullable opt) {
    CplatContextOptions default_opt = { 0 };

    if (!opt) {
        opt = &default_opt;
    }

    size_t context_padded_size = _cplat_align(sizeof (CplatContext), CPLAT_STRUCT_ALGINMENT);
    size_t alloc_size = context_padded_size + sizeof (_CplatContext_X11);

    void *mem = malloc(alloc_size);
    if (!mem) {
        _cplat_fmt_error(NULL,
            CPLAT_STATUS_NO_MEM, 0,
            "Failed to allocate $[u32] bytes", (uint32_t)alloc_size
        );

        return NULL;
    }

    memset(mem, 0, alloc_size);

    CplatContext *context = mem;
    context->generic_data = (unsigned char *)mem + context_padded_size;

    if (!init_x11(context, opt)) {
        free(mem);
        return NULL;
    }

    return context;
}

CPLATDEF void _cplat_context_destroy_x11(CplatContext *context) {
    _CplatContext_X11 *X = context->generic_data;
    XCloseDisplay(X->display);
    X->display = NULL;
    free(context);
}

CPLATDEF void *_cplat_context_get_native_handle_x11(const CplatContext *context) {
    _CplatContext_X11 *X = context->generic_data;
    return X->display;
}

#endif
