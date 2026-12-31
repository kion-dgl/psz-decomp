// FUN_overlay_12__0211ebe4 - readable. matched: src/ov012/FUN_overlay_12__0211ebe4.c
/* CRC-pad, Blowfish-encrypt, and Base32-encode a 33-byte voucher payload. */
#define OV_SELF_0211EBE4
#define OV012A_V_CRT_MEMCPY_2
#define OV012A_V_MEM_FILLZEROBYTES_3
#include "psz_ov012_a.h"

#ifdef __cplusplus
extern "C" {
#endif
char *CityFacA_VoucherEncryptPayload(void *self, const unsigned char *input, int length)
{
    unsigned char buffer[33];
    unsigned char key[8];
    unsigned crc;
    if (length > 33) return 0;
    Mem_FillZeroBytes(buffer, 0, 33);
    Mem_FillZeroBytes(key, 0, 8);
    crt_memcpy(buffer, input, length);
    unsigned char *buf = buffer;
    crc = CityFacA_VoucherCalcCrc32(self, input, length);
    {
        int i;
        unsigned char *dst = buf + length;
        i = 0;
        length = 33 - length;
        for (; i < length; i++)
            dst[i] = (OV_U8PTR(&crc))[i % 4];
    }
    {
        unsigned char mask = 0;
        for (int i = 0; i < 6; i++)
            mask |= 1 << i;
        buffer[32] &= ~mask;
    }
    unsigned value = CityFacA_VoucherCalcCrc32(self, buf + 4, 29);
    OV012A_DEREF_U32(buffer) = value;
    {
        unsigned tmp = value;
        int i = 0;
        do {
            key[i] = g_CityFacA_VoucherHexChars[tmp & 0xf];
            tmp >>= 4;
            i++;
        } while (i < 8);
    }
    CityFacA_Cipher_0211EBE4 *cipher = (CityFacA_Cipher_0211EBE4 *)psz_new(0x104c);
    if (cipher)
        cipher = (CityFacA_Cipher_0211EBE4 *)CityFacA_BlowfishCtor(cipher, key, 8);
    if (cipher) {
        unsigned *p = OV_PTR(unsigned *, buf + 4);
        for (int i = 0; i < 7; i++) {
            *p ^= value;
            p++;
        }
        CityFacA_BlowfishEncryptBuffer(cipher, buf + 4, 29);
    }
    if (cipher)
        delete cipher;
    return CityFacA_VoucherEncodeBase32(self, buffer, 33);
}
#ifdef __cplusplus
}
#endif
