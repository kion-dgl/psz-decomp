// FUN_overlay_12__02121c44 - readable. matched: src/ov012/FUN_overlay_12__02121c44.c
/* Advance guild confirmation and NPC party recruitment sub-states. */
#define OV_SELF_02121C44
#define OV012A_V_CITYFACA_GUILDRESETPROMPTSTATE_1
#include "psz_ov012_a.h"

int CityFacA_GuildProcessSubState(unsigned char *self, int *state){int prev=OV012A_DEREF_S32(self+ 3220),ok=1;OV012A_DEREF_S32(self+ 3220)=*state;switch(*state){case 0:return CityFacA_GuildStartFadeOut(self);case 1:case 4:CityFacA_GuildResetPromptState(self);break;case 2:case 3:OV012A_DEREF_S32(self+ 3224)-=1;OV012A_DEREF_S32(self+ 88)=OV012A_DEREF_S32(self+ 3224);*state=1;break;case 5:if(CityFacA_QuestListIsNpcPartyFull(self+ 72)){CityFacA_QuestListCommitNpcParty(self+ 72);CityFacA_GuildDestroyNpcMenu(self+ 72);CityFacA_GuildResetPromptState(self);*state=7;}else ok=0;break;case 6:break;}if(ok)OV012A_DEREF_S32(self+ 3212)=0;else OV012A_DEREF_S32(self+ 3220)=prev;return 1;}
