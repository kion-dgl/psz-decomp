// FUN_overlay_12__02132020 - readable. matched: src/ov012/FUN_overlay_12__02132020.c
/* Traverse the task child tree and return the facility task matching the given id. */
#define OV_SELF_02132020
#include "psz_ov012_c.h"

void *CityFacC_FacTask_FindChildById(int id, void **obj)
{
    if (obj) {
        void **root = obj[7];
        while (root) {
            void **node = root;
            while (node) {
                if (AsyncTask_MatchesId(node, g_CityFacC_FacTaskTypeTag) && id == (int)node[2]) return node;
                node = node[5];
            }
            root = root[7];
        }
    }
    return 0;
}
