// FUN_overlay_15__0213653c - readable. matched: src/ov015/FUN_overlay_15__0213653c.c
/* Configure layer visibility mask and color-effect bit for a GX window. */
#define OV_SELF_0213653C
#include "psz_ov015_b.h"

void WifiPlayB_SetGxWindowMask(int display, unsigned int window, unsigned int mask, int effect) {
    unsigned int bits;
    OvVu16 *reg;
    switch(window) {
    case 0:
        if(display==1) {
            reg=OV015B_REG_SUB_WININ_PTR;
            bits=(*reg&~63u)|(mask<<0);
            if(effect)bits|=32;
            *reg=OV_U16(bits);
        } else {
            reg=OV015B_REG_MAIN_WININ_PTR;
            bits=(*reg&~63u)|(mask<<0);
            if(effect)bits|=32;
            *reg=OV_U16(bits);
        }
        break;
    case 1:
        if(display==1) {
            reg=OV015B_REG_SUB_WININ_PTR;
            bits=(*reg&~16128u)|(mask<<8);
            if(effect)bits|=8192;
            *reg=OV_U16(bits);
        } else {
            reg=OV015B_REG_MAIN_WININ_PTR;
            bits=(*reg&~16128u)|(mask<<8);
            if(effect)bits|=8192;
            *reg=OV_U16(bits);
        }
        break;
    case 2:
        if(display==1) {
            reg=OV015B_REG_SUB_WINOUT_PTR;
            bits=(*reg&~16128u)|(mask<<8);
            if(effect)bits|=8192;
            *reg=OV_U16(bits);
        } else {
            reg=OV015B_REG_MAIN_WINOUT_PTR;
            bits=(*reg&~16128u)|(mask<<8);
            if(effect)bits|=8192;
            *reg=OV_U16(bits);
        }
        break;
    case 3:
        if(display==1) {
            reg=OV015B_REG_SUB_WINOUT_PTR;
            bits=(*reg&~63u)|(mask<<0);
            if(effect)bits|=32;
            *reg=OV_U16(bits);
        } else {
            reg=OV015B_REG_MAIN_WINOUT_PTR;
            bits=(*reg&~63u)|(mask<<0);
            if(effect)bits|=32;
            *reg=OV_U16(bits);
        }
        break;
    }
}
