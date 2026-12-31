// FUN_overlay_4__0212b2d0 - readable. matched: src/ov004/FUN_overlay_4__0212b2d0.c
/* Query the targeted enemy's summary and update the enemy info HUD banner. */
#define OV_SELF_0212B2D0
#include "psz_ov004.h"

typedef struct { unsigned char b[20]; } FieldHud_TargetHudUpdateEnemy_Name;
typedef struct { int d, e; } FieldHud_TargetHudUpdateEnemy_Pair;
typedef struct { FieldHud_TargetHudUpdateEnemy_Name name; int a, b, c; FieldHud_TargetHudUpdateEnemy_Pair de; } FieldHud_TargetHudUpdateEnemy_Record;

int FieldHud_TargetHudUpdateEnemy(char *self, int *entry) {
    FieldHud_TargetHudUpdateEnemy_Record record;
    int id, selector;
    if (entry) {
        id = entry[16];
        selector = entry[14];
        if (FieldActorId_IsValid(id)) {
            if (EnemyInfo_QuerySummary(g_FieldHud_EnemyDbPtr, &record, id, selector) == 1) {
                FieldHud_TargetHudDrawEnemyInfo(self, &record);
                *(FieldHud_TargetHudUpdateEnemy_Name *)(self + 92) = record.name;
                OV_S32_AT(self, 112) = record.a;
                OV_S32_AT(self, 116) = record.b;
                OV_S32_AT(self, 120) = record.c;
                *(FieldHud_TargetHudUpdateEnemy_Pair *)(self + 124) = record.de;
                OV_S32_AT(self, 68) = 0;
                return 1;
            }
            CombatMode_OnNoOpA(g_FieldHud_EnemyDbPtr, id);
        }
    }
    return 0;
}
