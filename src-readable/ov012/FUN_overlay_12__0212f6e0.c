// FUN_overlay_12__0212f6e0 - readable. matched: src/ov012/FUN_overlay_12__0212f6e0.c
/* Load resources and spawn the 3D enemy actor for the currently selected bestiary entry. */
#define OV_SELF_0212F6E0
#include "psz_ov012_c.h"

void CityFacC_EnemyViewer_SpawnSelectedModel(int *self)
{
    int cur_key = (OV012C_S16PTR((OV_CPTR(self)+ 80)))[self[59]];
    int count, index, i;
    const int *keys;
    int *object, *manager, *child;
    Vec position;
    unsigned cur_field;
    if ((cur_key >= 61 && cur_key <= 68) || cur_key < 0 || cur_key >= 69) return;
    index = -1;
    count = 0;
    keys = CityFacC_CatalogData_GetEnemyIds(&count);
    for (i = 0; i < count; i++) {
        if (keys[i] == cur_key) { index = i; break; }
    }
    if (index < 0) return;
    EnemyResourceCache_LoadSync(g_StageResourceMgr, cur_key);
    object = OV012C_S32PTR(psz_new(212));
    if (object) {
        EnemyActor_Ctor(object, 4, cur_key);
        object[0] = (int)g_CityFacC_EnemyActorIdTable;
    }
    self[66] = (int)object;
    if (self[66]) {
        Enemy_InitStatsAndSubObj(OV_VPTR(self[66]));
        FieldEntity_Show(OV_VPTR(self[66]));
        switch (cur_key) {
        case 48:
        case 49:
        case 50:
        case 51:
            ModelPartList_SetPartVisible(OV_VPTR(self[66]), 1, 0);
            break;
        case 28:
            StageActorTable_BindSlotAnim(OV_VPTR(self[66]), 0, 4, 0, 0);
            StageActor_SetModelSlot(OV_VPTR(self[66]), 0, 4, 15 << 12);
            break;
        }
        self[65] = g_CityFacC_EnemyPreviewTable[index].anim;
        StageEvent_StartTrack(OV_VPTR(self[66]), 0, self[65], 4096, 0);
        position.x = g_CityFacC_EnemyPreviewTable[index].x;
        position.y = g_CityFacC_EnemyPreviewTable[index].y;
        position.z = 0;
        *(Vec *)(self[66] + 56) = position;
        *OV012C_U16PTR((self[66] + 68))= g_CityFacC_EnemyPreviewTable[index].rot;
        manager = g_ResMgr;
        if (manager) {
            child = *OV012C_S32PPTR((OV_CPTR(manager)+ manager[25] * 4 + 64));
            if (child) {
                child[31] = g_CityFacC_EnemyPreviewTable[index].cam;
                child[30] |= 2;
            }
        }
        cur_field = (*OV012C_VOL_PTR(unsigned, 0x04000000)& 0x1f00u) >> 8;
        *OV012C_VOL_PTR(unsigned, 0x04000000)= (*OV012C_VOL_PTR(unsigned, 0x04000000)& 0xffffe0ffu) | ((cur_field & ~1u) << 8);
        self[56] = 3;
    }
    self[16] = 4;
}
