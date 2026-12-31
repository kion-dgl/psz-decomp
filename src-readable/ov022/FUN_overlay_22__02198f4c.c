// FUN_overlay_22__02198f4c - readable. matched: src/ov022/FUN_overlay_22__02198f4c.c
/* Trigger HP-gated floor-grid waves, traps, or split-phase transitions for Humilias. */
#define OV_SELF_02198F4C
#include "psz_ov022.h"

int BossMech_CoreCheckPhaseEvent(int *self) {
    int level;
    int mode;
    if (self[80] >= self[79]) {
        level = ((int *)self[2])[24];
        mode = (OV_PTR(signed char *, self))[312];
        if ((mode == 0 && level <= 3072) || (mode == 1 && level <= 2048) || (mode == 2 && level <= 1024)) {
            BossMech_ActorSendSplitAnchor(OV_VPTR(self[1]), 3);
            return 1;
        }
        if (level >= 2048) {
            if ((OV_PTR(signed char *, self))[308] == 0) {
                signed char buf[4];
                int category;
                unsigned int random;
                signed char choice;
                buf[0] = 0;
                buf[1] = 0;
                buf[2] = 0;
                buf[3] = 0;
                category = g_DifficultyState[13];
                choice = 1;
                random = FieldRand_Mod(2);
                if (category >= 0 && category < 3 && random < 2)
                    choice = g_BossMech_GridWaveChoices[category][random];
                buf[0] = choice;
                BossMech_ActorSendGridTrap(OV_VPTR(self[1]), buf);
            }
        } else {
            signed char buf[4];
            unsigned int first;
            unsigned int second;
            buf[0] = 0;
            buf[1] = 0;
            buf[2] = 0;
            buf[3] = 0;
            first = FieldRand_Mod(8);
            second = FieldRand_Mod(4);
            buf[0] = first;
            buf[1] = second;
            BossMech_ActorSendGridWave(OV_VPTR(self[1]), buf);
        }
    }
    return 0;
}
