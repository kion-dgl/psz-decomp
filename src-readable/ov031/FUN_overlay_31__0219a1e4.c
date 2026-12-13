// FUN_overlay_31__0219a1e4 - readable. matched: src/ov031/FUN_overlay_31__0219a1e4.c
/* Build and broadcast a Blade network action packet (reserving grid cell or facing yaw). */
#define OV031_ARM_CALL_ATEXIT
#define OV_SELF_0219A1E4
#include "psz_ov031.h"

void BossMother_BladeSendNetCmd(BossMotherBladeActor *blade, int cmd)
{
    BossMotherBladeNetFrame frame;
    unsigned short yaw;

    frame.cell = blade->cur_cell;
    yaw = blade->yaw;
    switch (cmd) {
    case 0:
    case 1:
    case 4:
    case 5:
    case 6:
        break;
    case 2: {
        void *grid;
        frame.cell = BossMother_BladeSelectNextCell(blade);
        grid = g_BossMother_GridInstance;
        if (!grid) {
            if (!(g_BossMother_GridInitGuard & 1)) {
                BossMother_GridCtor(g_BossMother_GridStorage);
                crt_register_atexit(g_BossMother_GridStorage, BossMother_GridDtor, g_BossMother_GridAtExitNodeC);
                g_BossMother_GridInitGuard |= 1;
            }
            grid = g_BossMother_GridStorage;
        }
        BossMother_GridReserveCell(grid, &frame.cell);
        blade->reserved_cell = frame.cell;
        break;
    }
    case 3:
        yaw = BossMother_BladeCalcCardinalYaw(blade);
        break;
    }
    OV031_VOLATILE_PKT(frame)->pkt.length = 1;
    frame.pkt.zero = 0;
    OV031_VOLATILE_PKT(frame)->pkt.type = 0;
    OV031_VOLATILE_PKT(frame)->pkt.reserved = 0;
    OV031_VOLATILE_PKT(frame)->pkt.cmd = 0;
    OV031_VOLATILE_PKT(frame)->pkt.cell = -1;
    OV031_VOLATILE_PKT(frame)->pkt.yaw = 0;
    OV031_VOLATILE_PKT(frame)->pkt.type = 4;
    OV031_VOLATILE_PKT(frame)->pkt.reserved = 0;
    OV031_VOLATILE_PKT(frame)->pkt.length = 4;
    frame.pkt.opcode[0] = 0;
    frame.pkt.sender_id = blade->actor_id;
    frame.pkt.cmd = cmd;
    frame.pkt.cell = frame.cell;
    frame.pkt.yaw = yaw;
    NetSession_SendPacket(&frame.pkt);
}
