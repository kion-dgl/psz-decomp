// FUN_overlay_12__0212a94c - readable. matched: src/ov012/FUN_overlay_12__0212a94c.c
/* Process ready/timeout/cancel/disconnect flags during active negotiation. */
#define OV_SELF_0212A94C
#include "psz_ov012_b.h"

int CityFacB_TradeMgr_CheckNegotiateFlags(int *self) {
    if (OV012B_EBOOL_NZ(self[114])) {
        if (OV012B_EBOOL_NZ(self[120])) {
            CityFacB_TradeMgr_ResetReadyState(self);
            CityFacB_TradeNet_SendSyncComplete(self);
            return 1;
        }
        self[125]++;
        if (self[125] >= 9000) {
            CityFacB_TradeMgr_ClearHandlers(self);
            CityFacB_TradeMgr_ShowDialog(self, 11, 1, -1, CityFacB_TradeMgr_CloseSession, 0);
            CityFacB_TradeMgr_ResetReadyState(self);
            CityFacB_TradeNet_SendTimeout(self);
            return 1;
        }
    }
    if (!CityFac_ItemList_IsOpen()) {
        if (OV012B_EBOOL_NZ(self[115])) {
            CityFacB_TradeMgr_EnterNegotiate(self);
            CityFacB_TradeMgr_ShowDialog(self, 6, 1, -1, 0, 0);
            return 1;
        }
        if (OV012B_EBOOL_NZ(self[122])) {
            CityFacB_TradeMgr_ClearHandlers(self);
            CityFacB_TradeMgr_ShowDialog(self, 19, 1, -1, CityFacB_TradeMgr_CloseSession, 0);
            CityFacB_TradeNet_SendCancel(self);
            return 1;
        }
        if (OV012B_EBOOL_NZ(self[119])) {
            CityFacB_TradeMgr_ClearHandlers(self);
            CityFacB_TradeMgr_ShowDialog(self, 17, 1, -1, CityFacB_TradeMgr_CloseSession, 0);
            return 1;
        }
        if (OV012B_EBOOL_NZ(self[116])) {
            CityFacB_TradeMgr_ClearHandlers(self);
            CityFacB_TradeMgr_ShowDialog(self, 9, 1, -1, CityFacB_TradeMgr_CloseSession, 0);
            return 1;
        }
        if (OV012B_EBOOL_NZ(self[113])) {
            CityFacB_TradeMgr_ClearHandlers(self);
            CityFacB_TradeMgr_ShowDialog(self, 25, 1, -1, CityFacB_TradeMgr_CloseSession, 0);
            return 1;
        }
    }
    return 0;
}
