// FUN_overlay_4__02122148 - readable. matched: src/ov004/FUN_overlay_4__02122148.c
/* Copy a 24-byte Mag feed item row record. */
#define OV_SELF_02122148
#include "psz_ov004.h"

typedef struct
{
    unsigned int a, b, c, d;
}
FieldHud_MagMenuCopyRow_Header_02122148;
typedef struct
{
    FieldHud_MagMenuCopyRow_Header_02122148 header;
    unsigned int e, f;
}
FieldHud_MagMenuCopyRow_Record;
void *FieldHud_MagMenuCopyRow(FieldHud_MagMenuCopyRow_Record *p, const FieldHud_MagMenuCopyRow_Record *record)
{
    p->header=record->header;
    p->e=record->e;
    p->f=record->f;
    return p;
}
