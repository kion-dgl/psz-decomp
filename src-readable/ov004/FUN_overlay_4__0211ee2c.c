// FUN_overlay_4__0211ee2c - readable. matched: src/ov004/FUN_overlay_4__0211ee2c.c
/* Construct the party status bar, its three member slots, and its text display. */
#define OV_SELF_0211EE2C
#include "psz_ov004.h"

void *FieldHud_PartyBarCtor(unsigned char *self, unsigned int owner)
{
    OV_U32_AT(self, 0)=OV004_ADDR_U32(g_FieldHud_PartyBarVtable);
    crt_construct_array(self+4, 3, 44, OV004_FN_LIFECYCLE(g_FieldHud_PartyBarSlotCtorThumb), OV004_FN_LIFECYCLE(g_FieldHud_PartyBarSlotDtorThumb));
    OV_S32_AT(self, 136)=0;
    OV_U32_AT(self, 140)=owner;
    OV_S32_AT(self, 144)=0;
    OV_S32_AT(self, 148)=0;
    OV_S32_AT(self, 152)=0;
    FieldHud_PartyBarInitTextCanvas(self);
    QuestTracker_MarkDirty(G8InteractPrompt_Get());
    return self;
}
