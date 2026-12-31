// FUN_overlay_12__021275fc - readable. matched: src/ov012/FUN_overlay_12__021275fc.c
/* Return the localized attribute name string for the selected fortification slot. */
#define OV_SELF_021275FC
#include "psz_ov012_a.h"

char *CityFacA_FortifyGetAttrLabel(char *self){CityFacA_Resource_021275FC *r;
 switch(OV012A_DEREF_U32(self+24)){
 case 0:r=*(CityFacA_Resource_021275FC **)(self+12);return r->table->text(r,12);
 case 1:r=*(CityFacA_Resource_021275FC **)(self+12);return r->table->text(r,13);
 case 2:r=*(CityFacA_Resource_021275FC **)(self+12);return r->table->text(r,14);
 case 3:r=*(CityFacA_Resource_021275FC **)(self+12);return r->table->text(r,15);
 default:return 0;
 }
}
