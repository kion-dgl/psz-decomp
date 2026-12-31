// FUN_overlay_12__02131668 - readable. matched: src/ov012/FUN_overlay_12__02131668.c
/* Create or update the confirmation/status dialog box owned by the title-reward UI. */
#define OV_SELF_02131668
#include "psz_ov012_c.h"

void CityFacC_TitleReward_ShowDialog(unsigned char *self, int text, int first_val, int second_val, int third_val, int fourth_val)
{
    Params ptr=*(Params *)((unsigned int)g_CityFacC_TitleRewardDlgTemplate);
    ptr.v[0]=text;
    ptr.v[2]=first_val;
    ptr.v[3]=second_val;
    ptr.v[4]=third_val;
    ptr.v[5]=fourth_val;
    if(*OV012C_S32PTR((self+472))!=-1)CityFacC_FacDialog_UpdateById(*OV012C_S32PTR((self+472)),self,&ptr);
    else *OV012C_S32PTR((self+472))=CityFacC_FacDialog_Spawn(self,&ptr);
}
