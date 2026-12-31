// FUN_overlay_12__02125e8c - readable. matched: src/ov012/FUN_overlay_12__02125e8c.c
/* Clear the dialog box text surface and destroy its base dialog object. */
#define OV_SELF_02125E8C
#define OV012A_V_CITYFACA_DIALOGBASE_DTOR_1
#include "psz_ov012_a.h"

void *CityFacA_DialogBoxDtorBase(char *self){CityFacA_Resource_02125E8C *resource;void *surface;OV012A_DEREF_U32(self)=((unsigned int)g_CityFacA_DialogBoxVtbl);resource=*(CityFacA_Resource_02125E8C **)(self+92);surface=resource->table->surface(resource);if(surface)TextBoxCanvas_FillSurfaceRect(surface,40,49,170,90);CityFacA_DialogBase_Dtor(self);return self;}
