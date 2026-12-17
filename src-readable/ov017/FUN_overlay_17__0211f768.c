// FUN_overlay_17__0211f768 - readable. matched: src/ov017/FUN_overlay_17__0211f768.c
/* Initialize the fixed GX command header words for count 160-byte sprite quad packets. */
#define OV_SELF_0211F768
#include "psz_ov017.h"

void StorySprite_InitGxCmdTemplates(void *sprite, StoryGxQuadTemplate *pkt_iter, unsigned int quad_count)
{
    StoryGxQuadTemplate *pkt_end = pkt_iter + quad_count;

    do {
        pkt_iter->words[0] = 0x292b2a17;
        pkt_iter->words[3] = 0;
        pkt_iter->words[6] = 0;
        pkt_iter->words[7] = 0;
        pkt_iter->words[8] = 0;
        pkt_iter->words[9] = 0x1000;
        pkt_iter->words[12] = 0;
        pkt_iter++;
    } while (pkt_iter < pkt_end);
}
