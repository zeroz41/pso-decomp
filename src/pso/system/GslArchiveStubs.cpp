#include "types.h"
#include "pso/system/GslArchiveStubs.h"

int gsl_archive_close_stub(s32, GslArchiveEntry *, s32) {
    return 0;
}

void system_init_stub(void) {}

void system_shutdown_stub(void) {}

int gsl_archive_owner_stub(void) {
    return 0;
}
