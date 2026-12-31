// FUN_overlay_12__02124464 - readable. matched: src/ov012/FUN_overlay_12__02124464.c
/* Zero MD5 context internal buffers and free the context. */
#define OV_SELF_02124464
#define OV012A_V_MEM_FILLZEROBYTES_1
#include "psz_ov012_a.h"

unsigned int *CityFacA_Md5DtorDel(unsigned int *p) {*p=((unsigned int)g_CityFacA_Md5Vtbl);Mem_FillZeroBytes(p+1,0,8);Mem_FillZeroBytes(p+3,0,16);Mem_FillZeroBytes(p+7,0,64);psz_delete(p);return p;}
