// FUN_overlay_4__0212a630 - readable. matched: src/ov004/FUN_overlay_4__0212a630.c
/* Draw off-room directional party member icons on the field or city minimap. */
#define OV_SELF_0212A630
#include "psz_ov004.h"

typedef struct {
    unsigned char pad_head[24];
    struct {
        unsigned char raw[16];
        int active;
    } slots[4];
    unsigned char pad_mid[680];
    int base_x;
    int base_y;
    signed char cursor[4];
} FieldHudMinimapPanel4;

#ifdef __cplusplus
extern "C" {
#endif

void FieldHud_MinimapDrawRemoteDir(FieldHudMinimapPanel4 *panel, int slot_idx)
{
    FieldHudTwelvePairs three_pos;
    FieldHudPair bottom_pos[3], top_pos[3];
    FieldHudFourPairs one_pos;
    FieldHudEightPairs two_pos;
    int area_event[5], dir_counts[4];
    FieldHudDrawPair sprite_field, sprite_city;
    FieldHudU16x4 icon_glyphs;
    int local_kind, other_kind, peer_idx, local_slot, tex_handle;
    signed char *other_peer, *local_peer;

    top_pos[0].x = (panel->base_x - 5) << 12;
    top_pos[0].y = (panel->base_y - 18) << 12;
    top_pos[1].x = panel->base_x << 12;
    top_pos[1].y = (panel->base_y - 25) << 12;
    top_pos[2].x = (panel->base_x + 5) << 12;
    top_pos[2].y = (panel->base_y - 18) << 12;

    bottom_pos[0].x = (panel->base_x - 3) << 12;
    bottom_pos[0].y = (panel->base_y + 13) << 12;
    bottom_pos[1].x = (panel->base_x + 2) << 12;
    bottom_pos[1].y = (panel->base_y + 13) << 12;
    bottom_pos[2].x = (panel->base_x + 7) << 12;
    bottom_pos[2].y = (panel->base_y + 13) << 12;

    one_pos = g_FieldHud_MinimapOnePeerPos;
    two_pos = g_FieldHud_MinimapTwoPeerPos;
    three_pos = g_FieldHud_MinimapThreePeerPos;
    icon_glyphs = g_FieldHud_MinimapRemoteGlyphs;

    local_slot = G10_LocalPlayerGetId();
    local_peer = G8Party_GetMemberState(local_slot);
    G8Session_InitDesc(area_event, g_FieldHud_StageDescPtr);
    tex_handle = G9UiTexMgr_GetGaugeCtx(G8PopupFont_GetBank());

    if (!local_peer)
        return;

    if (OV_BOOL_TEST(local_peer[0] == 1)) {
        int dir;
        G10_IconApplyDefaults(&panel->slots[slot_idx]);
        panel->slots[slot_idx].active = 0;
        if (QuestSceneFlow_GetInstance()[2])
            return;
        FbMem_ZeroBytes(dir_counts, 16);
        for (peer_idx = 0; peer_idx < 4; peer_idx++) {
            if (local_slot == peer_idx)
                continue;
            other_peer = G8Party_GetMemberState(peer_idx);
            if (!other_peer)
                continue;
            if (!G10_ZoneGetMapTable(g_FieldHud_StageDescPtr, other_peer[2]))
                continue;
            dir = AreaManager_FindPathDirection(g_FieldHud_StageDescPtr, area_event[1], local_peer[2], other_peer[2]);
            if (dir != -1)
                dir_counts[dir]++;
        }
        other_peer = G8Party_GetMemberState(slot_idx);
        if (other_peer && !OV_BOOL_TEST(other_peer[0] == 0)) {
            if (G10_ZoneGetMapTable(g_FieldHud_StageDescPtr, other_peer[2])) {
                dir = AreaManager_FindPathDirection(g_FieldHud_StageDescPtr, area_event[1], local_peer[2], other_peer[2]);
                if (dir != -1) {
                    vec16_zero(&sprite_field);
                    G10_IconApplyDefaults(&sprite_field);
                    NNS_G2dPushMtx();
                    sprite_field.h[0] = icon_glyphs.h[slot_idx];
                    if (dir_counts[dir] == 1)
                        G8Minimap_CopyBasePos(&sprite_field.xy, &one_pos.p[dir]);
                    else if (dir_counts[dir] == 2)
                        G8Minimap_CopyBasePos(&sprite_field.xy, &two_pos.p[panel->cursor[dir]][dir]);
                    else
                        G8Minimap_CopyBasePos(&sprite_field.xy, &three_pos.p[panel->cursor[dir]][dir]);
                    SubHudSprite_Submit(&sprite_field, tex_handle);
                    NNS_G2dPopMtx();
                    if (dir_counts[dir] != panel->cursor[dir])
                        panel->cursor[dir]++;
                }
            }
        }
    } else {
        int *zone_state;
        G10_IconApplyDefaults(&panel->slots[slot_idx]);
        panel->slots[slot_idx].active = 0;
        if (QuestSceneFlow_GetInstance()[2])
            return;
        local_kind = -1;
        zone_state = G10_ZoneGetMapTable(g_FieldHud_StageDescPtr, local_peer[2]);
        if (!zone_state)
            return;
        if (!AreaKey_GetCityVariant(zone_state, &local_kind))
            return;
        if (local_kind == 0 || local_kind == 3)
            return;
        other_peer = G8Party_GetMemberState(slot_idx);
        if (!other_peer || !OV_BOOL_TEST(other_peer[0] == 0))
            return;
        zone_state = G10_ZoneGetMapTable(g_FieldHud_StageDescPtr, other_peer[2]);
        if (!zone_state)
            return;
        other_kind = -1;
        if (!AreaKey_GetCityVariant(zone_state, &other_kind))
            return;
        vec16_zero(&sprite_city);
        G10_IconApplyDefaults(&sprite_city);
        NNS_G2dPushMtx();
        if (other_kind == 1) {
            sprite_city.h[0] = icon_glyphs.h[slot_idx];
            G8Minimap_CopyBasePos(&sprite_city.xy, &bottom_pos[panel->cursor[0]]);
            SubHudSprite_Submit(&sprite_city, tex_handle);
            panel->cursor[0]++;
        } else if (other_kind == 2) {
            sprite_city.h[0] = icon_glyphs.h[slot_idx];
            G8Minimap_CopyBasePos(&sprite_city.xy, &top_pos[panel->cursor[1]]);
            SubHudSprite_Submit(&sprite_city, tex_handle);
            panel->cursor[1]++;
        }
        NNS_G2dPopMtx();
    }
}

#ifdef __cplusplus
}
#endif
