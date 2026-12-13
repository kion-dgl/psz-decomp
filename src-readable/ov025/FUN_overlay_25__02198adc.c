// FUN_overlay_25__02198adc - readable. matched: src/ov025/FUN_overlay_25__02198adc.c
/* Deleting destructor for the Roc attack AI state. */
#define OV_SELF_02198ADC
#include "psz_ov025.h"

char *EnemyOzette_RocAttackDelDtor(char *state)
{
    psz_delete(state);
    return state;
}
