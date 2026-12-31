// FUN_overlay_12__02135f78 - readable. matched: src/ov012/FUN_overlay_12__02135f78.c
/* Validate the selected exchange item and open the Photon Collector confirmation dialog. */
#define OV_SELF_02135F78
#include "psz_ov012_c.h"

int CityFacC_PhotonColl_OnSelectItem(Id_12 *input)
{
    char cur_name[24];
    int cur_price;
    Id_12 result, header, nameHeader;
    char *cur_self = g_CityFacC_PhotonCollInst;
    if (cur_self) {
        unsigned unused;
        Id_12 *hp;
        cur_price = 0;
        header = *input;
        hp = &header;
        if (CityFacC_PhotonColl_ValidateExchange(hp, unused, &cur_price, &result)) {
            const char *format;
            ItemIdKey_Copy(cur_self + 16, hp);
            ItemIdKey_Copy(cur_self + 20, &result);
            *OV012C_S32PTR((cur_self + 24))= cur_price;
            format = CityFacC_ShopMsg_LookupShopText(cur_self + 8, 3, 0);
            nameHeader = *input;
            if (!ItemText_ReadDesc(cur_name, &nameHeader, 1)) cur_name[0] = 0;
            CityFacC_ShopUi_OpenDialog(OV012C_S32PTR((cur_self + 12)), format, (unsigned)cur_name, 3,
                (unsigned)CityFacC_PhotonColl_ConfirmExchange, (unsigned)CityFacC_PhotonColl_CancelDialog, 0, 1);
            return 1;
        }
    }
    return 0;
}
