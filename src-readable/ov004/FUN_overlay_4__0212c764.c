// FUN_overlay_4__0212c764 - readable. matched: src/ov004/FUN_overlay_4__0212c764.c
/* Populate the remote party member listing and advance to list-browse state 3. */
#define OV_SELF_0212C764
#include "psz_ov004.h"

void FieldHud_PartyMenuEnterList(void *self){FieldHud_PartyMenuDrawMemberList(self);FieldHud_PartyMenuSetState(self,3);}
