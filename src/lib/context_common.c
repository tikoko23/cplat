#include "cplat.h"
#include "cplat_private.h"

CPLATDEF CplatContext *cplat_context_create(CplatContextPlatform platform, const CplatContextOptions *_Nullable opt) {
    CplatContext *context;

    switch (platform) {
#if CPLAT_WINDOW_SYSTEM & CPLAT_WINDOW_SYSTEM_X11
    case CPLAT_PLATFORM_X11:
        context = _cplat_context_create_x11(opt);
        break;
#endif
    default:
        _cplat_set_error_str(NULL, CPLAT_STATUS_UNSUPPORTED, 0, "Platform not supported");
        return NULL;
    }

    context->platform = platform;
    context->error = (CplatError) {
        .code = 0,
        .status = CPLAT_STATUS_OK,
        .message = tstrNew(),
    };

    return context;
}

CPLATDEF void cplat_context_destroy(CplatContext *_Nullable context) {
    if (!context) return;

    tstrFree(&context->error.message);

    CPLAT_BACKEND_PICKER_VOID(context, _cplat_context_destroy, context);
}

CPLATDEF const CplatError *cplat_context_get_error(const CplatContext *ctx) {
    if (ctx->error.status == CPLAT_STATUS_OK) return NULL;

    return &ctx->error;
}

CPLATDEF void *cplat_context_get_native_handle(const CplatContext *ctx) {
    CPLAT_BACKEND_PICKER(ctx, _cplat_context_get_native_handle, ctx);

    return NULL;
}
