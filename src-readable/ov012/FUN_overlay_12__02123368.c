// FUN_overlay_12__02123368 - readable. matched: src/ov012/FUN_overlay_12__02123368.c
/* Copy entered wide-character keyboard text and zero-pad remaining capacity. */
#define OV_SELF_02123368
#include "psz_ov012_a.h"

int CityFacA_SoftKbdCopyWideText(int *self, unsigned short *out, int capacity){int i,j,wide=0;if((unsigned)self[0]<=3&&(11&(1u<<self[0])))wide=1;if(!wide)return -1;if(!CityFacA_SoftKbdGetCharCount(self))return -1;if(out&&*OV_PTR(unsigned short **, self+34)){for(i=0;i<capacity&&i<self[36]&&(*OV_PTR(unsigned short **, self+34))[i];i++)out[i]=(*OV_PTR(unsigned short **, self+34))[i];for(j=i;j<capacity;j++)out[j]=0;return i;}return -1;}
