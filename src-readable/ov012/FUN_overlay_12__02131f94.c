// FUN_overlay_12__02131f94 - readable. matched: src/ov012/FUN_overlay_12__02131f94.c
/* Return whether no foreground child facility task is currently blocking input focus. */
#define OV_SELF_02131F94
#include "psz_ov012_c.h"

int CityFacC_FacTask_IsTopMost(int *obj)
{
    int *root,*node;
    if(!obj[8]) {
        root=OV012C_S32PTR(obj[7]);
        while(root) {
            node=root;
            while(node) {
                if(AsyncTask_MatchesId(node,obj[3])&&!node[8])return 0;
                node=OV012C_S32PTR(node[5]);
            }
            root=OV012C_S32PTR(root[7]);
        }
        return 1;
    }
    return 0;
}
