// FUN_overlay_12__021234d4 - readable. matched: src/ov012/FUN_overlay_12__021234d4.c
/* Return the current completion/confirm status word of the soft keyboard. */
#define OV_SELF_021234D4
#include "psz_ov012_a.h"

unsigned int CityFacA_SoftKbdGetResultState(char *object)
{
    return OV012A_DEREF_U32(object+ 168);
}
