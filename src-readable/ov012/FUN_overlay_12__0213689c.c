// FUN_overlay_12__0213689c - readable. matched: src/ov012/FUN_overlay_12__0213689c.c
/* Configure a facility dialog's message text, option layout, callbacks, and sprite cells. */
#define OV_SELF_0213689C
#include "psz_ov012_c.h"

void CityFacC_FacDialog_Configure(unsigned char *self, const int *params)
{
    const signed char *text;
    int cur_length;
    *OV012C_S32PTR((self + 64))= params[3];
    *OV012C_S32PTR((self + 68))= 0;
    *OV012C_S32PTR((self + 72))= params[0];
    *OV012C_S32PTR((self + 76))= params[1];
    *OV012C_S32PTR((self + 80))= params[2];
    *OV012C_S32PTR((self + 84))= params[3];
    *OV012C_S32PTR((self + 88))= params[4];
    *OV012C_S32PTR((self + 92))= params[5];
    *OV012C_S32PTR((self + 96))= params[6];
    *OV012C_S32PTR((self + 100))= params[7];
    *OV012C_S32PTR((self + 104))= params[8];
    text = OV012C_CS8PTR(params[0]);
    self[108] = 0;
    if (text) {
        const signed char *start = text;
        for (cur_length = 0; cur_length < 256; cur_length++, text++) {
            if (*text == 0) {
                crt_memcpy(self + 108, start, cur_length + 1);
                break;
            }
        }
    }
    if (params[1] == 1) CityFacC_SpriteMgr_PatchCellList(OV_CVPTR(g_CityFacC_DialogCellPatchList), 28);
}
