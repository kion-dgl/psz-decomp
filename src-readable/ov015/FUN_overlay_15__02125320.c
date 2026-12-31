// FUN_overlay_15__02125320 - readable. matched: src/ov015/FUN_overlay_15__02125320.c
/* Display the step banner graphic appropriate for the current UI mode. */
#define OV_SELF_02125320
#include "psz_ov015_a.h"

void WifiPlayA_ShowStepBanner(int index) {int mode;WifiPlayA_SceneGetBannerModes(&mode,0);if(mode==1)WifiPlayB_TopBannerShow(index);else if(mode==2)WifiPlayB_StepIconSetMode(index);}
