// FUN_overlay_12__021298f4 - readable. matched: src/ov012/FUN_overlay_12__021298f4.c
/* Request closing the active trade partner lobby window if open. */
#define OV_SELF_021298F4
#include "psz_ov012_b.h"

void CityFacB_TradeLobby_RequestClose(void) {
    void *object=g_CityFacB_TradeLobbyPtr;
    if(object) CityFacB_TradeLobby_SetClosing(object);
}
