// FUN_overlay_20__02198234 - readable. matched: src/ov020/FUN_overlay_20__02198234.c
/* Handle boss event commands to set status flags or trigger enraged phase scaling. */
#define OV_SELF_02198234
#include "psz_ov020.h"

void BossReyburn_OnEventCommand(int *self,int command) { switch(command){case 2:self[59]|=1;break;case 4:self[59]|=2;break;case 0:StageActorTable_BindSlotAnim(self,0,4,0,0);StageActor_SetModelSlot(self,0,4,OV_VPTR(4096));StageActor_SetScaleAndRefresh(self,0x1266);self[59]|=64;break;} }
