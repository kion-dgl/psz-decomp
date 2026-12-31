// FUN_overlay_15__02120c80 - readable. matched: src/ov015/FUN_overlay_15__02120c80.c
/* Run a timed WCM association sequence for a target AP request. */
#define OV_SELF_02120C80
#define OV015A_V_AT1_MI_CPUCOPY8_1
#define OV015A_V_AT1_MI_CPUFILL8_2
#define OV015A_V_OS_RECEIVEMESSAGE_2
#define OV015A_V_OS_SETALARM_1
#define OV015A_V_WIFIPLAYA_WCMSTARTSEARCH_1
#include "psz_ov015_a.h"

#pragma opt_propagation off

int WifiPlayA_WcmConnectToAp(unsigned *request, void *result)
{
    unsigned alarm[11], event, option;
    int running = 1, status = -1, phase = 0, retries, i;

    if (request[9] == 0)
        option = 0x80000;
    else if (request[9] == 1)
        option = 0xc0000;
    option |= 0x30000;
    AT1_MI_CpuFill8(g_WifiPlayA_WcmConnectKey, 0, 96);
    if (request[10] == 5)
        g_WifiPlayA_WcmConnectKey[0] = 1;
    else if (request[10] == 13)
        g_WifiPlayA_WcmConnectKey[0] = 2;
    else if (request[10] == 16)
        g_WifiPlayA_WcmConnectKey[0] = 3;
    else
        return -1;
    g_WifiPlayA_WcmConnectKey[1] = phase;
    AT1_MI_CpuCopy8(request + 11, &g_WifiPlayA_WcmConnectKey[phase * 20 + 2], request[10]);
    WCM_ClearApList();
    if (WifiPlayA_WcmStartSearch(0, request + 1, request[0], 0x30bffe)) {
        retries = 0;
        OS_CreateAlarm(alarm);
        OS_SetAlarm(alarm, 0x3fec42LL, WifiPlayA_WcmAlarmCb, 18);
        while (running) {
            OS_ReceiveMessage(g_WifiPlayA_WcmMsgQueueRaw, &event, 1);
            switch (event) {
            case 4:
            case 8:
                break;
            case 18:
                if (!phase)
                    running = 0;
                break;
            case 19:
                if (phase)
                    break;
                break;
            case 5:
                if (phase)
                    break;
                OS_CancelAlarm(alarm);
                if (WifiPlayA_WcmSnapshotApList(g_WifiPlayA_WcmConnectCfg, 1) != 1) {
                    running = 0;
                    break;
                }
                WifiPlayA_WcmCopySsid(request, g_WifiPlayA_WcmConnectCfg);
                for (i = 0; i < g_WifiPlayA_WcmConnectCfgU16[5]; i++) { /* note: delay loop */
                }
                if (!WifiPlayA_WcmStartConnect(g_WifiPlayA_WcmConnectCfg, g_WifiPlayA_WcmConnectKey, option)) {
                    running = 0;
                    break;
                }
                phase = 1;
                break;
            case 10:
                WifiPlayA_WcmCopySsid(request, g_WifiPlayA_WcmConnectCfg);
                if (!WifiPlayA_WcmStartConnect(g_WifiPlayA_WcmConnectCfg, g_WifiPlayA_WcmConnectKey, option))
                    running = 0;
                break;
            case 12:
                running = 0;
                status = 0;
                break;
            case 13:
                if (++retries < 3) {
                    if (!WifiPlayA_WcmStartConnect(g_WifiPlayA_WcmConnectCfg, g_WifiPlayA_WcmConnectKey, option))
                        running = 0;
                } else
                    running = 0;
                break;
            default:
                running = 0;
                break;
            }
        }
        OS_CancelAlarm(alarm);
        while (OS_ReceiveMessage(g_WifiPlayA_WcmMsgQueueRaw, &event, 0) == 1) {
        }
    }
    WifiPlayA_WcmStoreApEntry(result, g_WifiPlayA_WcmConnectCfg, status == 0);
    return status;
}
