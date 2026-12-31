// FUN_overlay_12__02122518 - readable. matched: src/ov012/FUN_overlay_12__02122518.c
/* Move the NPC recruitment cursor downward to the next enabled entry. */
#define OV_SELF_02122518
#define OV012A_V_G_CITYFACA_NPCPARTYSTATE_1
#define OV012A_V_G_CITYFACA_NPCCANDIDATETABLE_3
#include "psz_ov012_a.h"

void CityFacA_NpcMenuStepDown(signed char *p, int maximum) {int old=p[4],category=old>=(OV_PTR(int *, g_CityFacA_NpcPartyState))[1];p[4]++;while(!(OV_PTR(int *, g_CityFacA_NpcCandidateTable))[p[4]*2+1]||p[4]>maximum){if(p[4]>maximum)p[4]=0;if(p[4]!=4&&!(OV_PTR(int *, g_CityFacA_NpcCandidateTable))[p[4]*2+1])p[4]++;if(p[4]>=maximum)break;}if(old!=p[4]){int now=p[4]>=(OV_PTR(int *, g_CityFacA_NpcPartyState))[1];if(category!=now||category!=1)StageAudio_PlayCue(0,2,0,0,-1);}}
