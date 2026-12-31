// FUN_overlay_12__02126ec4 - readable. matched: src/ov012/FUN_overlay_12__02126ec4.c
/* Roll and apply the new weapon element level using the stage RNG. */
#define OV_SELF_02126EC4
#define OV012A_V_COMBATITEMDB_GETWEAPONGRINDREC_2
#include "psz_ov012_a.h"

int CityFacA_ElemSynthRollElementLevel(void *unused, unsigned *item, int value){
    if(BattleItem_SetElementLevel(item,value)){
        if(((int)(item[2]&0xe00)>>9)==0){
            unsigned char *data=CombatItemDB_GetWeaponGrindRec(item);
            if(data){
                unsigned count=data[5]>>5;
                CityFacA_U64_02126EC4 n=g_StageRngState[1]*g_StageRngState[0]+g_StageRngState[2];
                unsigned high;
                g_StageRngState[0]=n;
                if(count==0) high=(unsigned)(n>>32);
                else high=(unsigned)(((n>>32)*count)>>32);
                item[2]=(item[2]&0xfffff1ff)|((high+1)<<9);
            }
        }
        return 1;
    }
    return 0;
}
