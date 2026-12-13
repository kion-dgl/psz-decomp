// FUN_overlay_15__0211e750 - readable. matched: src/ov015/FUN_overlay_15__0211e750.c
/* Execute the AOSS discovery, key-exchange, and AP-config state machine. */
#define OV_SELF_0211E750
#define OV015A_V_G_WIFIPLAYA_AOSSCONTEXT_3
#define OV015A_V_G_WIFIPLAYA_AOSSSESSIONVARS_1
#define OV015A_V_WIFIPLAYA_HTONL_1
#include "psz_ov015_a.h"

#define RET_ERR(code) do { input[0x116] = (code); WifiPlayA_AossFreeBuffers(); return -1; } while (0)

int WifiPlayA_AossRunHandshake(unsigned char *input) {
    unsigned char records[24];
    unsigned char request[60];
    unsigned char payload[20];
    WifiPlayA_ShortPair_0211E750 retry_cfg = g_WifiPlayA_AossRetryConfig;
    WifiPlayA_ShortPair_0211E750 err_cfg = { 0, 0 };
    int enabled = 1;
    int errors = 0;
    /* note: declaration order preserved for stack layout */
    unsigned char peer[8];
    int peer_size;
    unsigned char descriptor[8];
    int timeval[2];
    unsigned char address_buf[8];
    int last_poll;
    int state = 0;
    int next_state;
    unsigned int address = 0;
    unsigned char *packet;
    int seconds, micros;
    int timeout;
    short count;
    int status_code, rc;

    WifiPlayA_MemSet(records, 0, 24);
    retry_cfg.a = OV_S16_AT(input, 262);
    if (retry_cfg.a == -1) retry_cfg.a = 10;
    err_cfg.a = OV_S16_AT(input, 266);
    if (err_cfg.a == -1) err_cfg.a = 10;
    retry_cfg.b = OV_S16_AT(input, 264);
    if (retry_cfg.b == -1) retry_cfg.b = 100;
    err_cfg.b = OV_S16_AT(input, 268);
    if (err_cfg.b == -1) err_cfg.b = 100;
    timeout = OV_S16_AT(input, 270);
    if (timeout == -1) timeout = 2000;

    WifiPlayA_AossInitContext(input);
    if ((OV_U32_AT(g_WifiPlayA_AossContext, 44) & 1) != 1) {
        WifiPlayA_AossSetStatus(19);
        RET_ERR(15);
    }

    count = 0;
    WifiPlayA_AossNotifyState(0);
    for (;;) {
        if (OV_VPTR_AT(g_WifiPlayA_AossContext, 4)) {
            WifiPlayA_AossFree(OV_VPTR_AT(g_WifiPlayA_AossContext, 4));
            OV_VPTR_AT(g_WifiPlayA_AossContext, 4) = 0;
        }
        last_poll = WifiPlayA_WcmScanAccessPoints(g_WifiPlayA_AossContext + 4);
        if (last_poll == -1) RET_ERR(15);
        rc = WifiPlayA_AossSelectApRecord(OV_VPTR_AT(g_WifiPlayA_AossContext, 4));
        if (rc == 4) RET_ERR(2);
        if (rc == 0) break;
        if (count >= retry_cfg.a) RET_ERR(1);
        WifiPlayA_SleepMs(retry_cfg.b);
        count = (short)(count + 1);
    }

    WifiPlayA_AossNotifyState(1);
    WifiPlayA_MemSet(request, 0, 60);
    if (WifiPlayA_AossBuildDefaultSsid(request)) RET_ERR(15);
    OV_VPTR_AT(g_WifiPlayA_AossContext, 12) = WifiPlayA_AossAlloc(88);
    if (OV_VPTR_AT(g_WifiPlayA_AossContext, 12) == 0) RET_ERR(15);
    WifiPlayA_MemSet(OV_VPTR_AT(g_WifiPlayA_AossContext, 12), 0, 88);
    for (count = 0; count < retry_cfg.a; count = (short)(count + 1)) {
        rc = WifiPlayA_WcmConnectToAp(request, OV_VPTR_AT(g_WifiPlayA_AossContext, 12));
        if (rc == -1) RET_ERR(15);
        if (rc == 0)
            if (rc || **OV_PTR(int **, (g_WifiPlayA_AossContext + 12)) == 1) break;
        WifiPlayA_SleepMs(retry_cfg.b);
    }
    if (count == retry_cfg.a) RET_ERR(15);

    if (WifiPlayA_AossStartupNetwork(0xc0a80b65, 0xffffff00, 0xc0a80b65)) {
        WifiPlayA_AossSetStatus(12);
        RET_ERR(15);
    }
    WifiPlayA_AossFreeBuffers();
    WifiPlayA_AossFillMacPrefixTable(3, records, input + 272);
    g_WifiPlayA_AossSessionVars = WifiPlayA_SockOpen(2, 2, 0);
    if (g_WifiPlayA_AossSessionVars < 0) RET_ERR(15);
    if (WifiPlayA_SockSetOpt(g_WifiPlayA_AossSessionVars, 65535, 1, &enabled, 4) < 0) {
        WifiPlayA_AossSetStatus(11);
        RET_ERR(15);
    }
    WifiPlayA_MemSet(address_buf, 0, 8);
    address_buf[1] = 2;
    OV_U32_AT(address_buf, 4) = WifiPlayA_Htonl(0xc0a80b65);
    OV_U16_AT(address_buf, 2) = WifiPlayA_Htons(0x5790);
    if (WifiPlayA_SockBind(g_WifiPlayA_AossSessionVars, address_buf, 8) < 0) RET_ERR(15);

    for (;;) {
        packet = OV015A_U8P_AT(g_WifiPlayA_AossContext, 20);
        WifiPlayA_MemSet(payload, 0, 20);
        OV_U32_AT(payload, 16) = 0xc0a80b65;
        *OV_PTR(unsigned int *, payload) = 0xc0a80b01;
        seconds = ((OvVs32)timeout) / 1000;
        micros = (((OvVs32)timeout) % 1000) * 1000;
        for (;;) {
            if (state == 1 && (signed char)g_WifiPlayA_AossPacketMeta[28] != 1) {
                if (g_WifiPlayA_AossSessionVars != -1) WifiPlayA_SockClose(g_WifiPlayA_AossSessionVars);
                g_WifiPlayA_AossSessionVars = -1;
                if (WifiPlayA_AossCleanupNetwork()) RET_ERR(15);
                OV_VPTR_AT(g_WifiPlayA_AossContext, 4) = WifiPlayA_AossAlloc(88);
                if (OV_VPTR_AT(g_WifiPlayA_AossContext, 4) == 0) RET_ERR(15);
                for (;;) {
                    if (OV_VPTR_AT(g_WifiPlayA_AossContext, 4)) {
                        WifiPlayA_AossFree(OV_VPTR_AT(g_WifiPlayA_AossContext, 4));
                        OV_VPTR_AT(g_WifiPlayA_AossContext, 4) = 0;
                    }
                    last_poll = WifiPlayA_WcmScanAccessPoints(g_WifiPlayA_AossContext + 4);
                    if (last_poll == -1) RET_ERR(15);
                    rc = WifiPlayA_AossSelectApRecord(OV_VPTR_AT(g_WifiPlayA_AossContext, 4));
                    if (rc == 4) RET_ERR(2);
                    if (rc == 0) break;
                    if (count >= retry_cfg.a) RET_ERR(1);
                    WifiPlayA_SleepMs(retry_cfg.b);
                    count = (short)(count + 1);
                }
                if (last_poll == -1) RET_ERR(15);
                OV_VPTR_AT(g_WifiPlayA_AossContext, 12) = WifiPlayA_AossAlloc(88);
                if (OV_VPTR_AT(g_WifiPlayA_AossContext, 12) == 0) RET_ERR(15);
                WifiPlayA_MemSet(OV_VPTR_AT(g_WifiPlayA_AossContext, 12), 0, 88);
                for (count = 0; count < retry_cfg.a; count = (short)(count + 1)) {
                    rc = WifiPlayA_WcmConnectToAp(request, OV_VPTR_AT(g_WifiPlayA_AossContext, 12));
                    if (rc == -1) RET_ERR(15);
                    if (rc == 0)
                        if (rc || **OV_PTR(int **, (g_WifiPlayA_AossContext + 12)) == 1) break;
                    WifiPlayA_SleepMs(retry_cfg.b);
                }
                if (count == retry_cfg.a) RET_ERR(15);
                address = WifiPlayA_AossAdvanceMaskedBits(OV_U32_AT(g_WifiPlayA_AossContext, 52), OV_U32_AT(g_WifiPlayA_AossContext, 56));
                if (WifiPlayA_AossStartupNetwork(address, OV_U32_AT(g_WifiPlayA_AossContext, 56), address)) {
                    WifiPlayA_AossSetStatus(12);
                    RET_ERR(15);
                }
                g_WifiPlayA_AossPacketMeta[28] = 1;
                WifiPlayA_AossFreeBuffers();
                g_WifiPlayA_AossSessionVars = WifiPlayA_SockOpen(2, 2, 0);
                if (g_WifiPlayA_AossSessionVars < 0) RET_ERR(15);
                if (WifiPlayA_SockSetOpt(g_WifiPlayA_AossSessionVars, 65535, 1, &enabled, 4) < 0) {
                    WifiPlayA_AossSetStatus(11);
                    RET_ERR(15);
                }
                WifiPlayA_MemSet(address_buf, 0, 8);
                address_buf[1] = 2;
                OV_U32_AT(address_buf, 4) = WifiPlayA_Htonl(address);
                OV_U16_AT(address_buf, 2) = WifiPlayA_Htons(0x5790);
                if (WifiPlayA_SockBind(g_WifiPlayA_AossSessionVars, address_buf, 8) < 0) RET_ERR(15);
            }
            if (WifiPlayA_AossDispatchCommand(state, payload, records, g_WifiPlayA_AossSessionVars) == -1) {
                WifiPlayA_AossSetStatus(state + 4096);
                RET_ERR(15);
            }
            WifiPlayA_MemSet(packet, 0, 1528);
            WifiPlayA_WcmResetApInfo(descriptor);
            WifiPlayA_WcmSetApTag(g_WifiPlayA_AossSessionVars, descriptor);
            timeval[0] = seconds;
            timeval[1] = micros;
            if (WifiPlayA_SockSelect(g_WifiPlayA_AossSessionVars + 1, descriptor, 0, 0, timeval) <= 0) {
                errors++;
                if (errors > err_cfg.a) {
                    if (state == 0) WifiPlayA_AossSetStatus(15);
                    else if (state == 1) WifiPlayA_AossSetStatus(16);
                    else WifiPlayA_AossSetStatus(17);
                    status_code = -1;
                    goto cleanup; /* note: shared exit path */
                }
                WifiPlayA_SleepMs(err_cfg.b);
                continue;
            }
            peer_size = 8;
            rc = WifiPlayA_SockRecvFrom(g_WifiPlayA_AossSessionVars, packet + 12, 1500, 0, peer, &peer_size);
            *OV_PTR(int *, packet) = g_WifiPlayA_AossSessionVars;
            OV_U32_AT(packet, 4) = WifiPlayA_Ntohs((unsigned short)rc);
            next_state = WifiPlayA_AossHandleHelloPacket(state, packet, &errors, records, g_WifiPlayA_AossSessionVars);
            if (next_state == 100) {
                status_code = 0;
                goto cleanup; /* note: shared exit path */
            }
            if (next_state == -1) {
                status_code = -1;
                goto cleanup; /* note: shared exit path */
            }
            if (state != next_state) {
                if (next_state == 2) {
                    if (g_WifiPlayA_AossSessionVars != -1) WifiPlayA_SockClose(g_WifiPlayA_AossSessionVars);
                    g_WifiPlayA_AossSessionVars = -1;
                    if (WifiPlayA_AossCleanupNetwork()) RET_ERR(15);
                    count = 0;
                    WifiPlayA_AossNotifyState(4);
                    for (;;) {
                        if (OV_VPTR_AT(g_WifiPlayA_AossContext, 4)) {
                            WifiPlayA_AossFree(OV_VPTR_AT(g_WifiPlayA_AossContext, 4));
                            OV_VPTR_AT(g_WifiPlayA_AossContext, 4) = 0;
                        }
                        last_poll = WifiPlayA_WcmScanAccessPoints(g_WifiPlayA_AossContext + 4);
                        if (last_poll == -1) RET_ERR(15);
                        rc = WifiPlayA_AossSelectApRecord(OV_VPTR_AT(g_WifiPlayA_AossContext, 4));
                        if (rc == 4) RET_ERR(2);
                        if (rc == 0) break;
                        if (count >= retry_cfg.a) RET_ERR(1);
                        WifiPlayA_SleepMs(retry_cfg.b);
                        count = (short)(count + 1);
                    }
                    OV_VPTR_AT(g_WifiPlayA_AossContext, 12) = WifiPlayA_AossAlloc(88);
                    if (OV_VPTR_AT(g_WifiPlayA_AossContext, 12) == 0) RET_ERR(15);
                    WifiPlayA_MemSet(OV_VPTR_AT(g_WifiPlayA_AossContext, 12), 0, 88);
                    for (count = 0; count < retry_cfg.a; count = (short)(count + 1)) {
                        rc = WifiPlayA_WcmConnectToAp(request, OV_VPTR_AT(g_WifiPlayA_AossContext, 12));
                        if (rc == -1) RET_ERR(15);
                        if (rc == 0)
                            if (rc || **OV_PTR(int **, (g_WifiPlayA_AossContext + 12)) == 1) break;
                        WifiPlayA_SleepMs(retry_cfg.b);
                    }
                    if (count == retry_cfg.a) RET_ERR(15);
                    if (WifiPlayA_AossStartupNetwork(address, OV_U32_AT(g_WifiPlayA_AossContext, 56), address)) {
                        WifiPlayA_AossSetStatus(12);
                        RET_ERR(15);
                    }
                    WifiPlayA_AossFreeBuffers();
                    g_WifiPlayA_AossSessionVars = WifiPlayA_SockOpen(2, 2, 0);
                    if (g_WifiPlayA_AossSessionVars < 0) RET_ERR(15);
                    if (WifiPlayA_SockSetOpt(g_WifiPlayA_AossSessionVars, 65535, 1, &enabled, 4) < 0) {
                        WifiPlayA_AossSetStatus(11);
                        RET_ERR(15);
                    }
                    WifiPlayA_MemSet(address_buf, 0, 8);
                    address_buf[1] = 2;
                    OV_U32_AT(address_buf, 4) = WifiPlayA_Htonl(address);
                    OV_U16_AT(address_buf, 2) = WifiPlayA_Htons(0x5790);
                    if (WifiPlayA_SockBind(g_WifiPlayA_AossSessionVars, address_buf, 8) < 0) RET_ERR(15);
                }
                state = next_state;
                break;
            } else {
                state = next_state;
                if (errors > err_cfg.a) {
                    if (next_state == 0) WifiPlayA_AossSetStatus(15);
                    else if (next_state == 1) WifiPlayA_AossSetStatus(16);
                    else WifiPlayA_AossSetStatus(17);
                    status_code = -1;
                    goto cleanup; /* note: shared exit path */
                }
                WifiPlayA_SleepMs(err_cfg.b);
                break;
            }
        }
    }

cleanup: /* note: shared exit label */
    if (g_WifiPlayA_AossSessionVars != -1) WifiPlayA_SockClose(g_WifiPlayA_AossSessionVars);
    g_WifiPlayA_AossSessionVars = -1;
    if (WifiPlayA_AossCleanupNetwork()) RET_ERR(15);
    if (status_code) {
        unsigned char err_code;
        switch (WifiPlayA_AossGetStatus()) {
        case 15: err_code = 3; break;
        case 16: err_code = 4; break;
        case 17: err_code = 5; break;
        case 20: err_code = 7; break;
        case 21: err_code = 8; break;
        default: err_code = 15; break;
        }
        RET_ERR(err_code);
    }
    if (WifiPlayA_AossParseApProfile(input)) RET_ERR(6);
    return 0;
}
