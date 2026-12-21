// FUN_overlay_12__0211fb50 - readable. matched: src/ov012/FUN_overlay_12__0211fb50.c
/* Initialize the optional NPC party recruitment child widget. */
#define OV_SELF_0211FB50
#include "psz_ov012_a.h"

void CityFacA_QuestListInitNpcChild(char *self) { void *child=OV012A_DEREF_VPTR(self+ 3016); if(child) CityFacA_NpcMenuInit(child,OV012A_DEREF_U32(self)); }
