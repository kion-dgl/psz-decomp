// FUN_overlay_12__021259d0 - readable. matched: src/ov012/FUN_overlay_12__021259d0.c
/* Pack DS MAC address and save data, encrypt with Blowfish, and format voucher lines. */
#define OV_SELF_021259D0
#define OV012A_ARM_CRT_MEMCPY
#define OV012A_ARM_MEM_FILLZEROBYTES
#define OV012A_V_EQUIPBAG_GETINSTANCE_1
#define OV012A_V_SAVEMGR_GETACTIVERECORD_3
#define OV012A_V_G8SAVEMGR_GETSTATS_2
#define OV012A_V_PSZ_NEW_ARRAY_1
#include "psz_ov012_a.h"

#ifdef __cplusplus
extern "C" {
#endif
void CityFacA_PassMachineBuildVoucher(int *self) {
    unsigned char hardware[6]; CityFacA_Packet_021259D0 packet;
    char *encoded; int count;
    int groups; int column;
    CityFacA_Crc_021259D0 *crc; const char *newline;
    const char *space; int pos;

    Mem_FillZeroBytes(hardware, 0, 6);
    OS_GetMacAddress(hardware);
    crc = (CityFacA_Crc_021259D0 *)psz_new(0x404);
    if (crc) crc = (CityFacA_Crc_021259D0 *)CityFacA_VoucherEncoderCtor(crc);
    if (crc) {
        Mem_FillZeroBytes(&packet, 0, 32);
        SaveMgr_PrepareWrite(EquipBag_GetInstance());
        signed char *profile = SaveMgr_GetActiveRecord(EquipBag_GetInstance());
        signed char *session = G8SaveMgr_GetStats(EquipBag_GetInstance());
        crt_memcpy(packet.name, profile + 2, 12);
        packet.word7 = OV012A_DEREF_U32(profile + 104);
        packet.word2 = OV012A_DEREF_U32(profile + 44);
        packet.mac[0] = hardware[2];
        packet.mac[1] = hardware[3];
        packet.mac[2] = hardware[4];
        packet.mac[3] = hardware[5];
        packet.field_0 = session[0x64a];
        packet.field_2 = profile[32];
        packet.field_3 = profile[34];
        packet.field_1 = profile[33];
        packet.field_4 = 1;
        packet.field_5 = (unsigned char)profile[37];
        packet.field_6 = (unsigned char)profile[38];
        packet.field_7 = (unsigned char)profile[39];
        packet.field_8 = (unsigned char)profile[40];
        packet.field_9 = (unsigned char)profile[42];
        encoded = CityFacA_VoucherEncryptPayload(crc, &packet, 32);
        if (encoded && !self[18]) {
            unsigned size = G10_StrLen(encoded) * 4;
            self[18] = (int)psz_new_array(size);
            if (self[18]) {
                Mem_FillZeroBytes(OV_VPTR(self[18]), 0, size);
                count = G10_StrLen(encoded);
                pos = 0; groups = 0; column = 0; (OV_CPTR(self[18]))[pos++] = g_CityFacA_VoucherFmtStrings[5][0]; newline = g_CityFacA_VoucherFmtStrings[5]; 
                for (int j = 0; j < 6; j++)
                    (OV_CPTR(self[18]))[pos++] = g_CityFacA_VoucherFmtStrings[4][0];
                for (int i = 0; i < count; i++) {
                    (OV_CPTR(self[18]))[pos++] = encoded[i];
                    groups++;
                    column++;
                    if (groups % 3 == 0) {
                        (OV_CPTR(self[18]))[pos++] = g_CityFacA_VoucherFmtStrings[4][0];
                        (OV_CPTR(self[18]))[pos++] = g_CityFacA_VoucherFmtStrings[4][0];
                        column++;
                    }
                    if (column % 16 == 0) {
                        (OV_CPTR(self[18]))[pos++] = newline[0];
                        for (int j = 0; j < 6; j++)
                            (OV_CPTR(self[18]))[pos++] = g_CityFacA_VoucherFmtStrings[4][0];
                    }
                }
            }
        }
    }
    if (crc)
        delete crc;
}
#ifdef __cplusplus
}
#endif
