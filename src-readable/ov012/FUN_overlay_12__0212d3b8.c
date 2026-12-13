// FUN_overlay_12__0212d3b8 - readable. matched: src/ov012/FUN_overlay_12__0212d3b8.c
/* Look up a quest clear count by quest ID, adjusting for multiplayer offset. */
#define OV_SELF_0212D3B8
#include "psz_ov012_b.h"

int CityFacB_QuestRecord_GetClearById(void *ctx, int id, int category) {
    int i;
    if(G8NetMode_IsMultiplayer(OV012B_SYM_VPTR0(g_Arm9_NetSessionCtx)))id-=120000;
    for(i=0;i<29;i++)if(id==(OV_S16PTR((OV012B_SYM_U32_0(g_Arm9_QuestIdTable))))[i])return CityFacB_QuestRecord_GetClearCount(ctx,i,category);
    return 0;
}
