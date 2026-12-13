// FUN_overlay_12__021257f8 - readable. matched: src/ov012/FUN_overlay_12__021257f8.c
/* Hash the entered password with MD5 and match against the 20 reward digests. */
#define OV_SELF_021257F8
#define OV012A_V_CITYFACA_MD5UPDATE_1
#include "psz_ov012_a.h"

int CityFacA_PassMachineVerifyCode(char *self) {
    unsigned context[23]; unsigned digest[4];
    CityFacA_Enabled_021257F8 enabled; int i;
    CityFacA_Md5Ctor(context);
    CityFacA_Md5Init(context);
    CityFacA_Md5Update(context, self + 48, 16);
    CityFacA_Md5Final(context, digest);
    for (i = 0; i < 21; i++) {
        if (CRT_MemCmp(digest, g_CityFacA_PasswordSalt[i], 16) == 0) {
            enabled = g_CityFacA_PasswordHashes;
            if (enabled.v[i]) {
                CityFacA_Md5DtorBase(context);
                return i;
            }
            CityFacA_Md5DtorBase(context);
            return -1;
        }
    }
    CityFacA_Md5DtorBase(context);
    return -1;
}
