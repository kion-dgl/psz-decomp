// FUN_overlay_15__02120b08 - readable. matched: src/ov015/FUN_overlay_15__02120b08.c
/* Run a timed WCM wireless scan and collect discovered AP entries. */
#define OV_SELF_02120B08
#define OV015A_V_G_WIFIPLAYA_AOSSCALLBACKS_2
#define OV015A_V_G_WIFIPLAYA_WCMMSGQUEUE_1
#define OV015A_V_OS_RECEIVEMESSAGE_1
#define OV015A_V_WIFIPLAYA_WCMPARSEBEACON_1
#include "psz_ov015_a.h"

int WifiPlayA_WcmScanAccessPoints(void **out) {
    unsigned int alarm[11];
    unsigned int message;
    OvVs32 result = -1;
    OvVs32 running = 1;
    int stopped = 0;
    int count = 0;
    int repeats = 0;
    struct WifiPlayA_ScanEntry_02120B08 *p;
    void *buffer;
    struct WifiPlayA_OutList_02120B08 *allocation;
    int i;

    if (!g_WifiPlayA_AossCallbacks.allocate || !g_WifiPlayA_AossCallbacks.release)
        return -1;
    p = (struct WifiPlayA_ScanEntry_02120B08 *)g_WifiPlayA_AossCallbacks.allocate(0x3000);
    if (!p)
        return -1;
    buffer = p;
    if (!WifiPlayA_WcmStartSearch(0, 0, 0, 0x30bffe)) {
        goto release; /* note: shared exit path */
    }
    OS_CreateAlarm(alarm);
    OS_SetAlarm(alarm, 0x3fec42LL, WifiPlayA_WcmNotifyScanDone, 19);
    do {
        OS_ReceiveMessage(g_WifiPlayA_WcmMsgQueue, &message, 1);
        switch (message) {
        case 19:
            if (!stopped) {
                if (repeats)
                    count = WifiPlayA_WcmSnapshotApList(p, 64);
                if (!WifiPlayA_WcmStopSearch()) {
                    goto cleanup; /* note: shared exit path */
                }
                stopped = 1;
            }
            break;
        case 5:
            if (!stopped) {
                if (repeats < 8)
                    repeats++; else {
                    count = WifiPlayA_WcmSnapshotApList(p, 64);
                    if (!WifiPlayA_WcmStopSearch()) {
                        goto cleanup; /* note: shared exit path */
                    }
                    stopped = 1;
                }
            }
            break;
        case 10:
            running = 0;
            result = 0;
            break;
        case 4:
        case 8:
        case 18:
            break;
        case 0:
        case 1:
        case 2:
        case 3:
        case 6:
        case 7:
        case 9:
        case 11:
        case 12:
        case 13:
        case 14:
        case 15:
        case 16:
        case 17:
        default:
            goto cleanup; /* note: shared exit path */
        }
    } while (running);
    if (count) {
        allocation = (struct WifiPlayA_OutList_02120B08 *)g_WifiPlayA_AossCallbacks.allocate((count - 1) * 84 + 88);
        if (!allocation) {
            goto cleanup; /* note: shared exit path */
        }
    } else {
        allocation = (struct WifiPlayA_OutList_02120B08 *)g_WifiPlayA_AossCallbacks.allocate(88);
        if (!allocation) {
            goto cleanup; /* note: shared exit path */
        }
    }
    *out = allocation;
    allocation->count = count;
    for (i = 0; i < count; i++)
        WifiPlayA_WcmParseBeacon(p++, &allocation->entries[i]);
cleanup: /* note: shared exit label */
    OS_CancelAlarm(alarm);
    while (OS_ReceiveMessage(g_WifiPlayA_WcmMsgQueue, &message, 0) == 1) {
    }
release: /* note: shared exit label */
    g_WifiPlayA_AossCallbacks.release(buffer);
    return result;
}
