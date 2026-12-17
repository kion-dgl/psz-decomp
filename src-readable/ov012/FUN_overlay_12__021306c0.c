// FUN_overlay_12__021306c0 - readable. matched: src/ov012/FUN_overlay_12__021306c0.c
/* Interpolate the 3D item preview camera distance smoothly between near and far presets. */
#define OV_SELF_021306C0
#include "psz_ov012_c.h"

void CityFacC_ItemCatalog_StepCamZoom(Self *self)
{
    int a, b, c, d, t; int type; Owner *owner; int *child;
    if (self->state != 1) return;
    owner = g_ResMgr;
    if (owner == 0 || self->obj == 0) return;
    child = owner->children[owner->idx];
    if (child == 0) return;
    type = self->items[self->item_idx].type;
    self->timer += 2;
    if (self->dir == 1) {
        a = g_CityFacC_ItemPreviewCamTable[type].f0c; c = g_CityFacC_ItemPreviewCamTable[type].fld_10; b = g_CityFacC_ItemPreviewCamTable[type].fld_04; d = g_CityFacC_ItemPreviewCamTable[type].fld_08;
    } else {
        a = g_CityFacC_ItemPreviewCamTable[type].fld_10; c = g_CityFacC_ItemPreviewCamTable[type].f0c; b = g_CityFacC_ItemPreviewCamTable[type].fld_08; d = g_CityFacC_ItemPreviewCamTable[type].fld_04;
    }
    t = self->timer;
    child[31] = (c * t + a * (16 - t)) >> 4;
    G10_ActorSetWorldPos(self->obj, g_CityFacC_ItemPreviewCamTable[type].fld_00, (d * t + b * (16 - t)) >> 4, 0);
    if (t >= 16) self->state = 0;
}
