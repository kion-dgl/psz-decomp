// FUN_overlay_12__021206b4 - readable. matched: src/ov012/FUN_overlay_12__021206b4.c
/* Scan list entries and return nonzero if any entry is enabled. */
#define OV_SELF_021206B4
#include "psz_ov012_a.h"

int CityFacA_QuestListCountSelectable(unsigned int *p) {
    int i = 0, count = OV012A_DEREF_S32(OV_CPTR(p) + 4); for (; i < count; i++) { if (OV012A_DEREF_U32(OV_CPTR(p) + i * 288 + 992)) return 1; } return 0;
}
