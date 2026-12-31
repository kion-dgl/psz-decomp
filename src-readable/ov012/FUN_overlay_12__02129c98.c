// FUN_overlay_12__02129c98 - readable. matched: src/ov012/FUN_overlay_12__02129c98.c
/* Send a trade invitation to the highlighted party member and close the lobby. */
#define OV_SELF_02129C98
#include "psz_ov012_b.h"

int CityFacB_TradeLobby_ConfirmPartner(int *obj) {
    if (obj[16] == 1 && obj[18] > 0) {
        int count_cur = 0, i;
        for (i = 0; i < 4; i++) {
            if (obj[19 + i]) {
                if (count_cur == obj[17]) {
                    CityFacB_TradeMgr_StartInvite(i);
                    CityFacB_TradeLobby_SetClosing(obj);
                    return 1;
                }
                count_cur++;
            }
        }
    }
    return 0;
}
