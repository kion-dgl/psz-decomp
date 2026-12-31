// FUN_overlay_20__0219a0d4 - readable. matched: src/ov020/FUN_overlay_20__0219a0d4.c
/* Return non-zero if this peer has authority to issue new BossReyburn AI commands. */
#define OV_SELF_0219A0D4
#include "psz_ov020.h"

int BossReyburn_AiCanIssueCommand(int *p) {int id;if(G8NetMode_CanRecruitNpc(OV_VPTR(((unsigned int)g_BossReyburn_GameConfig))))return 1;id=(g_BossReyburn_StageContext)[63];if(id!=-1)return id==p[48];return 0;}
