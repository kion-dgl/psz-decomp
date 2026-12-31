// FUN_overlay_4__02125764 - readable. matched: src/ov004/FUN_overlay_4__02125764.c
/* Copy a 20-byte inventory entry record (item payload plus bag slot index). */
#define OV_SELF_02125764
#include "psz_ov004.h"

typedef struct { unsigned int a, b, c, d, e; } FieldHud_ItemEntryAssign_Record;

void *FieldHud_ItemEntryAssign(FieldHud_ItemEntryAssign_Record *p, const FieldHud_ItemEntryAssign_Record *record) {
    typedef struct { unsigned int a, b, c, d; } Quad; *(Quad *)p = *(const Quad *)record; p->e = record->e; return p;
}
