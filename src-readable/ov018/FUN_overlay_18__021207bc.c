// FUN_overlay_18__021207bc - readable. matched: src/ov018/FUN_overlay_18__021207bc.c
/* Initialize the GX command headers and identity Z/matrix fields of quad command slots. */
#define OV_SELF_021207BC
#include "psz_ov018.h"

void WirelessMenu_AnimInitQuadCmds(void *unused_player, WirelessMenuAnimQuadCmd *quad_cmds,
                                   unsigned int quad_count)
{
    WirelessMenuAnimQuadCmd *end_cmd = quad_cmds + quad_count;
    do {
        quad_cmds->words[0] = 0x292b2a17;
        quad_cmds->words[3] = 0;
        quad_cmds->words[6] = 0;
        quad_cmds->words[7] = 0;
        quad_cmds->words[8] = 0;
        quad_cmds->words[9] = 0x1000;
        quad_cmds->words[12] = 0;
        quad_cmds++;
    } while (quad_cmds < end_cmd);
}
