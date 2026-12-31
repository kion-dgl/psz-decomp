// FUN_overlay_12__02129cd8 - readable. matched: src/ov012/FUN_overlay_12__02129cd8.c
/* Cancel partner selection, notify the trade manager, and close the lobby. */
#define OV_SELF_02129CD8
#include "psz_ov012_b.h"

int CityFacB_TradeLobby_Cancel(unsigned int *ctx) {
    if(ctx[16]==1) {
        ctx[23]=0;
        CityFacB_TradeMgr_ExitLobby();
        CityFacB_TradeLobby_SetClosing(ctx);
        return 1;
    }
    return 0;
}
