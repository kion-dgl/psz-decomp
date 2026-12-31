// FUN_overlay_15__02120ad0 - readable. matched: src/ov015/FUN_overlay_15__02120ad0.c
/* Request WCM disconnection and wait for the completion message. */
#define OV_SELF_02120AD0
#include "psz_ov015_a.h"

int WifiPlayA_WcmDisconnectSync(void) {
    int status_code = -1;
    if (WifiPlayA_WcmDisconnect()) {
        int cont = 1;
        do {
            int message;
            OS_ReceiveMessage(&g_WifiPlayA_WcmMsgQueue, &message, 1);
            if (message == 14) {
                cont = 0;
                status_code = 0;
            } else
                cont = 0;
        } while (cont);
    }
    return status_code;
}
