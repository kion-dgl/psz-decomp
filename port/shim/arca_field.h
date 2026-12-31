/* A resident neighbour shares the active player's coordinate system.
 * Positions are FX32. Room records store clockwise quarter turns. */
extern void *DAT_02108c68;
extern const char DAT_020f8d1c[];
extern void *FUN_02033418(void *, int, int);
extern u8 *FUN_02032ca0(void *, u32);
extern int FUN_02032f3c(void *, u32, u32);
extern void *FUN_02034b78(void), *FUN_0203515c(void *, void *, u32);
extern void *FUN_020bc2dc(void *, void *, int), *FUN_020bc51c(void *, const void *),
    *FUN_020ba440(void *);
extern void FUN_020416dc(void *, void *), FUN_02041740(void *);
extern void FUN_020350b0(void *), FUN_02037a84(void *), FUN_020415f8(void *);
extern void FUN_020380a8(void *, u16);

enum { ARCA_UNIT = 4096, ARCA_SPAN = 84 };
static struct {
    int dx, dz, turn, room, bank, area, near_side, far_side, width, near_start, far_start;
    u8 *model;
    u32 land[20], grid[0x2b4 / 4], floor[3];
} arca;

/* A surviving archive may be the one loaded two crossings ago. */
static int arca_primary_bank;
static void arca_release(void) {
    if (arca.model)
        FUN_02037a84(&arca.model);
    if (arca.grid[3])
        FUN_020350b0(arca.grid);
    if (arca.land[0])
        FUN_020415f8(arca.land);
    __builtin_memset(&arca, 0, sizeof arca);
}

extern void FUN_02041918(void *, void *), FUN_02030f7c(void *), FUN_0203352c(void);
extern void FUN_02042884(void), FUN_02032a64(void *);
extern const char DAT_020f8d14[];
extern void *FUN_02035028(void *);
static int arca_along(const int *p);
static int arca_side(const int *p);

/* Signed offset along (dz,-dx), in quarter units. Room keys follow
 * the generated AreaKey order. Makara's stairs are off-axis. */
static int makara_side(const u8 *room, int dir) {
    if (room[0] != 4)
        return 0;
    static const struct {
        u8 half, kind, variant, number;
        s8 side[4];
    } stairs[] = {
        {0, 0, 1, 1, {20, 0, 0, 0}},    /* ib1 */
        {0, 0, 1, 2, {20, 0, 0, 0}},    /* ib2 */
        {0, 0, 2, 1, {31, 0, 29, 0}},   /* ic1 */
        {0, 0, 2, 3, {30, 0, 30, 0}},   /* ic3 */
        {0, 1, 1, 1, {20, 20, 0, 0}},   /* lb1 */
        {0, 1, 1, 3, {0, 20, 0, 0}},    /* lb3 */
        {0, 1, 2, 1, {30, -6, 0, 0}},   /* lc1 */
        {0, 1, 2, 2, {31, -7, 0, 0}},   /* lc2 */
        {0, 4, 0, 1, {0, 0, 20, 0}},    /* na1 */
        {0, 4, 2, 2, {0, 0, -6, 0}},    /* nc2 */
        {0, 2, 1, 3, {0, 0, 20, 20}},   /* tb3 */
        {0, 2, 2, 3, {0, 30, -49, 30}}, /* tc3 */
        {0, 2, 3, 1, {0, 0, 20, 20}},   /* td1 */
        {0, 2, 3, 2, {0, 0, 20, 20}},   /* td2 */
        {0, 3, 1, 2, {-50, 0, 20, 19}}, /* xb2 */
        {2, 0, 2, 3, {-40, 0, -60, 0}}, /* ic3 */
        {2, 1, 2, 1, {20, -60, 0, 0}},  /* lc1 */
        {2, 1, 2, 2, {-40, -22, 0, 0}}, /* lc2 */
        {2, 2, 2, 3, {0, -40, 0, -60}}, /* tc3 */
    };
    for (unsigned i = 0; i < sizeof stairs / sizeof stairs[0]; i++) {
        if (stairs[i].half == room[4] && stairs[i].kind == room[8] && stairs[i].variant == room[12] &&
            stairs[i].number == room[16])
            return stairs[i].side[dir] * 1024;
    }
    return 0;
}

/* The B chamber variants set the first step one or two units
 * further out. TC3 uses a shorter approach on its south branch. */
static int stair_start(const u8 *room, int dir) {
    if (room[4] != 2)
        return 28;
    if (room[8] == 6)
        return 30;
    if (room[12] != 2)
        return 28;
    if ((room[8] == 1 && room[16] == 1) || (room[8] == 2 && dir == 2))
        return 29;
    return 30;
}

static int link_x(void) {
    return arca.dx * ARCA_SPAN * ARCA_UNIT + arca.dz * (arca.near_side + arca.far_side);
}
static int link_z(void) {
    return arca.dz * ARCA_SPAN * ARCA_UNIT - arca.dx * (arca.near_side + arca.far_side);
}

__attribute__((export_name("psz_link_shape"))) u32 psz_link_shape(void) {
    return arca.area | ((u32)(u8)(arca.near_side / 1024) << 8) | ((u32)arca.near_start << 16) |
           ((u32)arca.far_start << 24);
}

static void arca_rebase(int *v) {
    v[0] -= link_x();
    v[2] -= link_z();
    for (int i = 0; i < arca.turn; i++) {
        int x = v[0];
        v[0] = v[2];
        v[2] = -x;
    }
}
static void arca_exchange(u32 *a, u32 *b, int count) {
    for (int i = 0; i < count; i++) {
        u32 t = a[i];
        a[i] = b[i];
        b[i] = t;
    }
}

/* Move the game coordinate origin to the adjacent cell. Keep both
 * registered models, the camera, the player and the HUD alive. */
static void arca_enter(u8 *stage) {
    u8 *mgr = DAT_02108c84;
    if (*(u32 *)(mgr + 100) != 1)
        return;
    u8 *cam = *(u8 **)(mgr + 64 + *(u32 *)(mgr + 100) * 4);
    int old = stage[22], turn = arca.turn;
    if (!cam)
        return;
    void **obj = DAT_02108cf0;
    u8 *incoming = arca.model;
    u8 *pl = DAT_02108d04;
    FUN_02042884();
    if (DAT_02108c58)
        FUN_02030f7c(DAT_02108c58);
    FUN_0203352c();
    FUN_02032a64(stage);
    FUN_02032838(stage + 16, stage + 20);
    stage[18] = arca.room;
    u32 id;
    FUN_02032734(&id, stage, 0);

    /* The shared environment starts at +32. Only exchange room assets. */
    int previous_bank = arca_primary_bank;
    arca_primary_bank = arca.bank;
    arca.bank = previous_bank;
    arca_exchange(DAT_02108d64, arca.land, 8);
    arca_exchange(obj[1], arca.grid, 0x2b4 / 4);
    arca.model = *(u8 **)obj[0];
    *(u8 **)obj[0] = incoming;
    *(int *)(incoming + 108) = *(int *)(incoming + 116) = 0;
    FUN_020380a8(incoming, 0);
    arca_rebase((int *)(arca.model + 108));
    FUN_020380a8(arca.model, (u16)(turn * 16384));
    if (*(u8 **)(pl + 140))
        arca_rebase((int *)(*(u8 **)(pl + 140) + 108));
    arca_rebase((int *)(pl + 156));
    arca_rebase((int *)(pl + 168));
    arca_rebase((int *)(pl + 180));
    arca_rebase((int *)(pl + 296));
    FUN_02038084(pl, (u16)(*(u16 *)(pl + 192) + turn * 16384));
    arca_rebase((int *)(cam + 24));
    arca_rebase((int *)(cam + 36));
    arca_rebase((int *)(cam + 108));
    *(u16 *)(cam + 130) += turn * 16384;
    *(u16 *)(cam + 134) += turn * 16384;
    arca.dx = *(int *)(arca.model + 108) / (ARCA_SPAN * ARCA_UNIT);
    arca.dz = *(int *)(arca.model + 116) / (ARCA_SPAN * ARCA_UNIT);
    int side = arca.near_side;
    arca.near_side = arca.far_side;
    arca.far_side = side;
    int start = arca.near_start;
    arca.near_start = arca.far_start;
    arca.far_start = start;
    arca.turn = (-turn) & 3;
    arca.room = old;

    /* Record discovery before the stage manager sets room[51]'s visited bit,
     * in the same order as normal stage entry (FUN_02031754). */
    FUN_020b7530(FUN_020b77e4());
    FUN_02032974(stage);
    FUN_020334f0(stage + 36);
    FUN_overlay_4__02129c00(FUN_overlay_4__02129ed4(), stage + 36);
    if (DAT_02108c58)
        FUN_02030f54(DAT_02108c58);
    *(u32 *)(stage + 32) = 0xffffffffu;
    if (DAT_02108d68)
        FUN_0204285c(DAT_02108d68);
    FUN_020329e8(stage);
}

__attribute__((export_name("psz_arca_tick"))) void psz_arca_tick(void) {
    u8 *stage = DAT_02108c64;
    if (!(psz_host_debug_flags() & 8u) || !stage || !DAT_02108d64 ||
        (DAT_02108c5c && *(u32 *)DAT_02108c5c) || stage[20] != 1 || !stage[22] || *(u32 *)(stage + 8) ||
        !DAT_02108d04 || !DAT_02108cf0 || !DAT_02108c84)
        return;
    int *player = (int *)((u8 *)DAT_02108d04 + 156);
    if (arca.room && arca_along(player) > 48 * ARCA_UNIT) {
        arca_enter(stage);
        return;
    }
    int id = stage[22];
    u8 *here = FUN_02032ca0(stage, id);
    if (!here || (here[0] != 4 && here[0] != 6 && here[0] != 7) ||
        (*(int *)(here + 4) != 0 && *(int *)(here + 4) != 2))
        return;
    if (arca.room) {
        if (arca_along(player) > 10 * ARCA_UNIT &&
            (arca.area != 4 || arca_along(player) > 20 * ARCA_UNIT ||
             __builtin_abs(arca_side(player)) < 5 * ARCA_UNIT))
            return;
        for (int d = 0; d < 4; d++) {
            if (here[24 + d] == arca.room && FUN_02032f3c(stage, id, d))
                arca_release();
        }
    }
    for (int d = 0; d < 4; d++) {
        int dir = (d - here[36]) & 3;
        int forward = dir == 0 ? -player[2] : dir == 1 ? player[0] : dir == 2 ? player[2] : -player[0];
        int side = player[(dir & 1) ? 2 : 0] * (dir < 2 ? -1 : 1) - makara_side(here, dir);
        if (forward < 11 * ARCA_UNIT || __builtin_abs(side) > 7 * ARCA_UNIT)
            continue;
        int next = (s8)here[24 + d];
        if (next <= 0 || FUN_02032f3c(stage, id, d))
            continue;
        u8 *there = FUN_02032ca0(stage, next);
        if (!there || there[0] != here[0] || there[4] != here[4] || there[8] == 5)
            continue;
        if (arca.room == next)
            return;
        arca_release();
        void *archive = FUN_020ba894(132);
        if (!archive)
            return;
        u32 key[5];
        FUN_02032bfc(key, stage, next);
        __builtin_memset(arca.land + 4, 255, 8);
        __builtin_memset(arca.land + 10, 255, 28);
        arca.bank = arca_primary_bank == 1 ? 2 : 1;
        arca.land[0] = (u32)FUN_020bc2dc(archive, arca.bank == 1 ? "rq1" : "rq2", 0);
        if (!arca.land[0])
            return;
        FUN_020416dc(arca.land, key);
        FUN_02041740(arca.land);
        void *data = FUN_020bc51c((void *)arca.land[0], DAT_020f8d1c);
        void *info = FUN_020bc51c((void *)arca.land[0], DAT_020f8d14);
        if (!info || !data || (u16)arca.land[4] == 65535) {
            arca_release();
            return;
        }
        arca.land[7] = (u32)FUN_020ba440(data);
        /* Both constructors read this singleton synchronously. */
        void *saved = DAT_02108d64;
        DAT_02108d64 = arca.land;
        arca.land[1] = (u32)FUN_020ba440(info);
        FUN_02041918(arca.land, key);
        FUN_02035028(arca.grid);
        FUN_0203506c(arca.grid);
        FUN_02037a24(&arca.model);
        DAT_02108d64 = saved;
        if (!arca.model || !arca.grid[3]) {
            arca_release();
            return;
        }
        int local = (d - here[36]) & 3;
        arca.dx = (local == 1) - (local == 3);
        arca.dz = (local == 2) - (local == 0);
        arca.area = here[0];
        arca.near_side = makara_side(here, local);
        arca.far_side = makara_side(there, (d + 2 - there[36]) & 3);
        arca.near_start = stair_start(here, local);
        arca.far_start = stair_start(there, (d + 2 - there[36]) & 3);
        arca.width = arca.area == 7 ? 11600 : arca.area == 4 ? 10854 : 3 * ARCA_UNIT;
        arca.turn = (there[36] - here[36]) & 3;
        *(int *)(arca.model + 108) = link_x();
        *(int *)(arca.model + 116) = link_z();
        FUN_020380a8(arca.model, (u16)(-arca.turn * 16384));
        arca.room = next;
        return;
    }
}

static int arca_along(const int *p) { return p[0] * arca.dx + p[2] * arca.dz; }
static int arca_side(const int *p) { return p[0] * arca.dz - p[2] * arca.dx - arca.near_side; }

__attribute__((export_name("psz_arca_link"))) int psz_arca_link(void) {
    if (!arca.room || !DAT_02108d04 || !DAT_02108c64)
        return 0;
    int along = arca_along((int *)((u8 *)DAT_02108d04 + 0x9c));
    return (unsigned)1 | ((arca.dx + 1) << 1) | ((arca.dz + 1) << 3) |
           (((u8 *)DAT_02108c64)[40] == 2 ? 32 : 0) | ((u32)(along / 16) << 6);
}
