// FUN_overlay_12__02121ef8 - readable. matched: src/ov012/FUN_overlay_12__02121ef8.c
/* Format a prompt string and display it via the guild dialog manager. */
#define OV_SELF_02121EF8
#define OV012A_V_G_CITYFACA_GUILDSCENEINSTANCE_2
#define OV012A_V_FBMEM_ZEROBYTES_1
#include "psz_ov012_a.h"

#pragma opt_propagation off
void CityFacA_GuildShowFormattedDialog(const char *format, int argument, int a, int b, int c, int d, int e, int f, int g) {
    char text[256];
    unsigned config[9];
    unsigned char *owner;
    if (g_CityFacA_GuildSceneInstance) {
        if (format)
            TextFmt_Printf(text, 256, format, argument);
        else
            text[0] = 0;
        FbMem_ZeroBytes(config, 36);
        config[0] = (unsigned)text;
        config[3] = b;
        config[4] = e;
        config[2] = a;
        config[5] = f;
        config[6] = c;
        config[7] = d;
        config[8] = g;
        {
            int off = 0xca8;
            owner = g_CityFacA_GuildSceneInstance;
            if (CityFacA_GuildIsDialogActive())
                CityFacA_DialogMgr_OpenHandle(OV012A_DEREF_S32(owner + off), owner, config);
            else
                OV012A_DEREF_S32(owner + off) = CityFacA_DialogMgr_SetCallbacks(owner, config);
        }
    }
}
