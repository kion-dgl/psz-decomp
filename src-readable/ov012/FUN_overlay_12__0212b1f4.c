// FUN_overlay_12__0212b1f4 - readable. matched: src/ov012/FUN_overlay_12__0212b1f4.c
/* Show a trade dialog titled with the remote partner's player name. */
#define OV_SELF_0212B1F4
#include "psz_ov012_b.h"

void CityFacB_TradeMgr_ShowPartnerDialog(char *self, int subject, int index, int mode, int value, void (*first)(void), void (*second)(void)) {
    unsigned int config[6];
    void *resource=TextTable_LookupEntry(self+ 92,0,index);
    if(resource) {
        CityFacB_ConfirmDlg_CloseById(*OV_S32PTR((self+ 88)),self);
        *OV_S32PTR((self+ 88))=-1;
        config[0]=OV_U32(CityFacB_TradeNet_GetPartyMemberName(subject));
        config[1]=OV_U32(resource);
        config[2]=mode;
        config[3]=value;
        config[4]=OV_U32(first);
        config[5]=OV_U32(second);
        *OV_S32PTR((self+ 88))=CityFacB_ConfirmDlg_Create(self,config);
    }
}
