// FUN_overlay_4__0211ef44 - readable. matched: src/ov004/FUN_overlay_4__0211ef44.c
/* Destroy the party status bar singleton via virtual destructor and clear its global. */
#define OV_SELF_0211EF44
#include "psz_ov004.h"

void FieldHud_PartyBarDestroy(void){void *p=g_FieldHud_PartyBarInst;if(p){if(p)OV004_VCALL_DTOR(p);g_FieldHud_PartyBarInst=0;}}
