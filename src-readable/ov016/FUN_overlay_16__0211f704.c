// FUN_overlay_16__0211f704 - readable. matched: src/ov016/FUN_overlay_16__0211f704.c
/* Invoke vtable slot 5 (sync/finish) on a MovieStream object. */
#define OV_SELF_0211F704
#include "psz_ov016.h"

void MovieStream_Finish(void *stream)
{
    MovieStreamCallback *vtable = OV_PTR_AT(MovieStreamCallback *, stream, 0);
    vtable[5](stream);
}
