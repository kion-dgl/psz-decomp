// FUN_overlay_20__02198f3c - readable. matched: src/ov020/FUN_overlay_20__02198f3c.c
/* Return normalized fixed-point progress [0..1] along the active flight spline. */
#define OV_SELF_02198F3C
#define OV020_FX_RET_DIV
#include "psz_ov020.h"

#ifdef __cplusplus
extern "C" {
#endif

int BossReyburn_FlightGetSplineProgress(BossReyburnFlightHost *actor_host)
{
    int denom = BossReyburn_FlightGetSplineLength(actor_host);
    int has_len = OV_BOOL_TEST(denom > g_BossReyburn_ZeroFx);
    if (has_len)
        return Fx32_DivPtr(actor_host->flight_ctrl + 2, &denom).get();
    return 4096;
}

#ifdef __cplusplus
}
#endif
