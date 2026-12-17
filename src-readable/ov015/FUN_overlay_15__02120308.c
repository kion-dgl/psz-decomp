// FUN_overlay_15__02120308 - readable. matched: src/ov015/FUN_overlay_15__02120308.c
/* RC4-decrypt a buffer and validate its trailing CRC checksum. */
#define OV_SELF_02120308
#define OV015A_V_WIFIPLAYA_CALCCRC8_1
#define OV015A_V_WIFIPLAYA_MEMCPY_2
#define OV015A_V_WIFIPLAYA_RC4CRYPT_1
#define OV015A_V_WIFIPLAYA_RC4INIT_1
#include "psz_ov015_a.h"

int WifiPlayA_AossRc4DecryptVerify(const void *input, void *output, unsigned int size,
    unsigned int checksum, const void *prefix, const void *key, unsigned int keylen) {
    WifiPlayA_State_02120308 state;
    state.buffer = WifiPlayA_AossAlloc(size);
    if (!state.buffer) {
        WifiPlayA_AossSetStatus(2);
        return -1;
    }
    WifiPlayA_MemCpy(g_WifiPlayA_AossRc4SaltA, prefix, 2);
    WifiPlayA_MemCpy(g_WifiPlayA_AossRc4SaltB, key, keylen);
    WifiPlayA_Rc4Init(&state, g_WifiPlayA_AossRc4SaltA, keylen + 2, size);
    WifiPlayA_Rc4Crypt(&state, output, input, size);
    { unsigned int c = WifiPlayA_CalcCrc8(output, size); if (c != checksum) {
        WifiPlayA_AossSetStatus(18);
        WifiPlayA_AossFree(state.buffer);
        return -1;
    }
    }
    WifiPlayA_AossFree(state.buffer);
    return 0;
}
