#include <stdarg.h>
#include <stdint.h>

#include "ctl/format.h"

#include "cplat.h"
#include "cplat_private.h"

static CplatError global_error = { 0 };

CPLATDEF void _cplat_set_error(CplatContext *_Nullable context, CplatError err) {
    if (!context) {
        tstrFree(&global_error.message);
        global_error = err;
        return;
    }

    tstrFree(&context->error.message);
    context->error = err;
}

CPLATDEF void _cplat_fmt_error(CplatContext *_Nullable context, CplatStatus status, int code, const char *fmt, ...) {
    va_list args;
    va_start(args, fmt);

    TString msg = tFmtV(tsvNewFromC(fmt), args);

    va_end(args);

    _cplat_set_error(context, (CplatError) {
        .code = code,
        .status = status,
        .message = msg,
    });
}

CPLATDEF void _cplat_set_error_str(CplatContext *_Nullable context, CplatStatus status, int code, const char *text) {
    _cplat_set_error(context, (CplatError) {
        .code = code,
        .status = status,
        .message = tstrNewFromC(text),
    });
}

CPLATDEF uint64_t _cplat_align(uint64_t n, uint64_t k) {
    return (n + k - 1) / k * k;
}

CPLATDEF const CplatError *cplat_get_global_error(void) {
    if (global_error.status == CPLAT_STATUS_OK) return NULL;

    return &global_error;
}
