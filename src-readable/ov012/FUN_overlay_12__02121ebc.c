// FUN_overlay_12__02121ebc - readable. matched: src/ov012/FUN_overlay_12__02121ebc.c
/* Close active prompts and transition the guild counter state machine. */
#define OV_SELF_02121EBC
#include "psz_ov012_a.h"

void CityFacA_GuildChangeState(char *self, int next) { if(OV012A_DEREF_S32(self+ 3216)==6){switch(next){case 0:CityFacA_GuildCloseDialog();CityFacA_GuildResetPromptState(self);break;case 2:case 3:CityFacA_GuildCloseDialog();break;default:return;}OV012A_DEREF_S32(self+ 3216)=next;OV012A_DEREF_S32(self+ 3212)=0;} }
