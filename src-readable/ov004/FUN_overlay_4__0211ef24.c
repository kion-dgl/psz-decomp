// FUN_overlay_4__0211ef24 - readable. matched: src/ov004/FUN_overlay_4__0211ef24.c
/* Allocate and construct the party status bar singleton with its owner handle. */
#define OV_SELF_0211EF24
#include "psz_ov004.h"

void FieldHud_PartyBarCreate(unsigned int value) {void *p=psz_new(156);if(p)p=FieldHud_PartyBarCtor(p,value);g_FieldHud_PartyBarInst=p;}
