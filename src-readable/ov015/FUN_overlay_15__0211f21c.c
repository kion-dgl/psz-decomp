// FUN_overlay_15__0211f21c - readable. matched: src/ov015/FUN_overlay_15__0211f21c.c
/* Parse decrypted AOSS AP records and copy SSID/WEP credentials. */
#define OV_SELF_0211F21C
#define OV015A_V_G_WIFIPLAYA_AOSSCONTEXT_4
#define OV015A_V_WIFIPLAYA_MEMCPY_2
#define OV015A_V_WIFIPLAYA_MEMSET_1
#include "psz_ov015_a.h"

int WifiPlayA_AossParseApProfile(unsigned char *p) {
    unsigned char *out = p + 279;
    unsigned char *a = g_WifiPlayA_AossDecodedBlockA;
    unsigned char *b = g_WifiPlayA_AossDecodedBlockB;
    unsigned char *c = g_WifiPlayA_AossDecodedBlockC;
    unsigned char *d = g_WifiPlayA_AossDecodedBlockD;
    if (!out)
        return -1;
    *OV_PTR(unsigned short *, p) = (unsigned short)(g_WifiPlayA_AossContext.f2c & g_WifiPlayA_AossContext.fld_30);
    WifiPlayA_MemSet(out, 0, 340);
    if (*OV_PTR(unsigned short *, p) & 1) {
        WifiPlayA_MemCpy(out + 0, a + 48, OV015A_CU32_AT(a, 4));
        WifiPlayA_MemCpy(out + 6, a + 112, OV015A_CU32_AT(a, 4));
        WifiPlayA_MemCpy(out + 12, a + 176, OV015A_CU32_AT(a, 4));
        WifiPlayA_MemCpy(out + 18, a + 240, OV015A_CU32_AT(a, 4));
        if (WifiPlayA_IsPrintableAscii(OV_PTR(const char *, (a + 8)), WifiPlayA_StrLen(OV_PTR(const char *, (a + 8))))) {
            goto fail; /* note: shared exit path */
        }
        WifiPlayA_MemCpy(out + 24, a + 8, WifiPlayA_StrLen(OV_PTR(const char *, (a + 8))));
    }
    if (*OV_PTR(unsigned short *, p) & 2) {
        WifiPlayA_MemCpy(out + 57, b + 48, OV015A_CU32_AT(b, 4));
        WifiPlayA_MemCpy(out + 71, b + 112, OV015A_CU32_AT(b, 4));
        WifiPlayA_MemCpy(out + 85, b + 176, OV015A_CU32_AT(b, 4));
        WifiPlayA_MemCpy(out + 99, b + 240, OV015A_CU32_AT(b, 4));
        if (WifiPlayA_IsPrintableAscii(OV_PTR(const char *, (b + 8)), WifiPlayA_StrLen(OV_PTR(const char *, (b + 8))))) {
            goto fail; /* note: shared exit path */
        }
        WifiPlayA_MemCpy(out + 113, b + 8, WifiPlayA_StrLen(OV_PTR(const char *, (b + 8))));
    }
    if (*OV_PTR(unsigned short *, p) & 4) {
        if (WifiPlayA_IsPrintableAscii(OV_PTR(const char *, (c + 48)), *OV_PTR(const int *, (c + 4)) - 1)) {
            goto fail; /* note: shared exit path */
        }
        WifiPlayA_MemCpy(out + 146, c + 48, OV015A_CU32_AT(c, 4));
        if (WifiPlayA_IsPrintableAscii(OV_PTR(const char *, (c + 8)), WifiPlayA_StrLen(OV_PTR(const char *, (c + 8))))) {
            goto fail; /* note: shared exit path */
        }
        WifiPlayA_MemCpy(out + 210, c + 8, WifiPlayA_StrLen(OV_PTR(const char *, (c + 8))));
    }
    if (*OV_PTR(unsigned short *, p) & 8) {
        if (WifiPlayA_IsPrintableAscii(OV_PTR(const char *, (d + 48)), *OV_PTR(const int *, (d + 4)) - 1)) {
            goto fail; /* note: shared exit path */
        }
        WifiPlayA_MemCpy(out + 243, d + 48, OV015A_CU32_AT(d, 4));
        if (WifiPlayA_IsPrintableAscii(OV_PTR(const char *, (d + 8)), WifiPlayA_StrLen(OV_PTR(const char *, (d + 8))))) {
            goto fail; /* note: shared exit path */
        }
        WifiPlayA_MemCpy(out + 307, d + 8, WifiPlayA_StrLen(OV_PTR(const char *, (d + 8))));
    }
    p[0x116] = 0;
    return 0;
fail: /* note: shared exit label */
    WifiPlayA_MemSet(out, 0, 340);
    return -1;
}
