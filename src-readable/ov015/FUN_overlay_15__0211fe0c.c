// FUN_overlay_15__0211fe0c - readable. matched: src/ov015/FUN_overlay_15__0211fe0c.c
/* Dispatch an AOSS outbound command (hello, key, or config ack). */
#define OV_SELF_0211FE0C
#include "psz_ov015_a.h"

int WifiPlayA_AossDispatchCommand(int cmd, void *a, void *b, int c) {
    switch (cmd) {
    case 0:
        WifiPlayA_AossNotifyState(2);
        return WifiPlayA_AossSendKeyRequest(a, b, c);
    case 1:
        WifiPlayA_AossNotifyState(3);
        return WifiPlayA_AossSendConfigAck(a, b, c);
    case 2:
        WifiPlayA_AossNotifyState(5);
        return WifiPlayA_AossSendHelloRequest(a, b, c);
    }
    return -1;
}
