// FUN_overlay_11__021229e8 - readable. matched: src/ov011/FUN_overlay_11__021229e8.c
/* Return 1 if a cached 6-byte appearance snapshot matches the draft character's appearance bytes. */
#define OV_SELF_021229E8
#include "psz_ov011.h"

int CharCreate_AppearanceEquals(const unsigned char *cached, const CharCreateDraft *draft)
{
    if (cached[0] == draft->appearance[0] && cached[1] == draft->appearance[1]
        && cached[2] == draft->appearance[2] && cached[4] == draft->appearance[4]
        && cached[3] == draft->appearance[3] && cached[5] == draft->appearance[5])
        return 1;
    return 0;
}
