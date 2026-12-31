// FUN_overlay_4__0212b2a4 - readable. matched: src/ov004/FUN_overlay_4__0212b2a4.c
/* Display a field object's label when the target actor ID represents a stage object. */
#define OV_SELF_0212B2A4
#include "psz_ov004.h"

int FieldHud_TargetHudUpdateObject(void *p, unsigned int *r)
{
    if (r) {
        unsigned int id=r[16];
        if (ActorId_IsObject(id) && (r[13]&3)) {
            FieldHud_TargetHudDrawObjectName(p, id);
            return 1;
        }
    }
    return 0;
}
