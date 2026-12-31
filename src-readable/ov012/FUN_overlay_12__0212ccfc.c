// FUN_overlay_12__0212ccfc - readable. matched: src/ov012/FUN_overlay_12__0212ccfc.c
/* Dispatch a title unlock condition check via its member-function table. */
#define OV_SELF_0212CCFC
#include "psz_ov012_b.h"

#ifdef __cplusplus
extern "C" {
#endif

int CityFacB_TitleCond_Evaluate(Cond *condition) { return (condition->*g_CityFacB_TitleCondDispatchTbl[condition->kind])(); }

#ifdef __cplusplus
}
#endif
