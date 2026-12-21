// FUN_overlay_12__02120600 - readable. matched: src/ov012/FUN_overlay_12__02120600.c
/* Check whether a quest category ID is restricted in multiplayer mode. */
#define OV_SELF_02120600
#define OV012A_V_G_GAMECONFIG_1
#define OV012A_V_G8NETMODE_ISMULTIPLAYER_1
#include "psz_ov012_a.h"

int CityFacA_QuestIsRestrictedMulti(void *unused, int value) {
    if (G8NetMode_IsMultiplayer(g_GameConfig)) {
        int i;
        for (i = 0; i < 3; i++) if (value == g_CityFacA_MultiRestrictedIds.a[i]) return 1;
    }
    return 0;
}
