// FUN_overlay_12__02125ec0 - readable. matched: src/ov012/FUN_overlay_12__02125ec0.c
/* Clear the dialog box text surface, destroy base object, and free memory. */
#define OV_SELF_02125EC0
#define OV012A_V_CITYFACA_DIALOGBASE_DTOR_1
#include "psz_ov012_a.h"

void *CityFacA_DialogBoxDtorDel(char *self){CityFacA_Resource_02125EC0 *resource;void *surface;OV012A_DEREF_U32(self)=((unsigned int)g_CityFacA_DialogBoxVtbl);resource=*(CityFacA_Resource_02125EC0 **)(self+92);surface=resource->table->surface(resource);if(surface)TextBoxCanvas_FillSurfaceRect(surface,40,49,170,90);CityFacA_DialogBase_Dtor(self);psz_free_secondary(self);return self;}
