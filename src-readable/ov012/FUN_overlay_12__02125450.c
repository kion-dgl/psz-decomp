// FUN_overlay_12__02125450 - readable. matched: src/ov012/FUN_overlay_12__02125450.c
/* Initialize dialogs, keyboard, and reward prompts on entering a Password Machine state. */
#define OV_SELF_02125450
#define OV012A_V_CITYFACA_DIALOGBOXSETTEXT_1
#define OV012A_V_CITYFACA_DIALOGBOXADDOPTION_1
#include "psz_ov012_a.h"

#ifdef __cplusplus
extern "C" {
#endif
void CityFacA_PassMachineEnterState(int *self, unsigned state)
{
    void *child;
    const char *name, *format;
    char quantity_text[256], item_text[256];
    switch (state) {
    case 0:
        if (self[2] == 1)
            CityFacA_SoftKbdResetInput(CityFacA_SoftKbdGetInstance(), 0);
        else
            CityFacA_SoftKbdResetInput(CityFacA_SoftKbdGetInstance(), 1);
        self[16] = -1;
        child = HeapSys_AllocSmall(364);
        if (child) child = CityFacA_DialogBoxCtorBasic(child, self + 3, CityFacA_PassMachineGetResHandle(self + 3, 0));
        self[10] = (int)child;
        if (self[10])
            CityFacA_DialogBoxSetSelection(OV_VPTR(self[10]), 3);
        break;
    case 1:
        child = HeapSys_AllocSmall(364);
        if (child) child = CityFacA_DialogBoxCtorBasic(child, self + 3, CityFacA_PassMachineGetResHandle(self + 3, 0));
        self[10] = (int)child;
        if (self[10]) {
            CityFacA_DialogBoxSetSelection(OV_VPTR(self[10]), 4);
            CityFacA_DialogBoxAddOption(OV_VPTR(self[10]), 0);
        }
        break;
    case 2:
        child = HeapSys_AllocSmall(364);
        if (child) child = CityFacA_DialogBoxCtorBasic(child, self + 3, CityFacA_PassMachineGetResHandle(self + 3, 0));
        self[10] = (int)child;
        if (self[10]) {
            CityFacA_DialogBoxSetSelection(OV_VPTR(self[10]), 5);
            CityFacA_DialogBoxAddOption(OV_VPTR(self[10]), 0);
        }
        break;
    case 3:
        child = HeapSys_AllocSmall(364);
        if (child) child = CityFacA_DialogBoxCtorBasic(child, self + 3, CityFacA_PassMachineGetResHandle(self + 3, 0));
        self[10] = (int)child;
        if (self[10]) {
            name = CityFacA_PassMachineFormatReward(self);
            if (CityFacA_PassMachineIsStackReward(self) && name) {
                format = ((CityFacA_Res_02125450 *)(self + 3))->v3(2);
                TextFmt_Printf(quantity_text, 256, format, name);
                CityFacA_DialogBoxSetText(OV_VPTR(self[10]), quantity_text);
            } else
                CityFacA_DialogBoxSetSelection(OV_VPTR(self[10]), 1);
            CityFacA_DialogBoxAddOption(OV_VPTR(self[10]), 0);
        }
        break;
    case 4:
        child = HeapSys_AllocSmall(364);
        if (child) child = CityFacA_DialogBoxCtorBasic(child, self + 3, CityFacA_PassMachineGetResHandle(self + 3, 0));
        self[10] = (int)child;
        if (self[10]) {
            name = CityFacA_PassMachineFormatReward(self);
            if (name) {
                format = ((CityFacA_Res_02125450 *)(self + 3))->v3(9);
                TextFmt_Printf(item_text, 256, format, name);
                CityFacA_DialogBoxSetText(OV_VPTR(self[10]), item_text);
            }
            CityFacA_DialogBoxAddOption(OV_VPTR(self[10]), 0);
        }
        break;
    case 5:
        child = HeapSys_AllocSmall(364);
        if (child) child = CityFacA_DialogBoxCtorBasic(child, self + 3, CityFacA_PassMachineGetResHandle(self + 3, 0));
        self[10] = (int)child;
        if (self[10])
            CityFacA_DialogBoxSetSelection(OV_VPTR(self[10]), 8);
        break;
    case 6:
        child = HeapSys_AllocSmall(364);
        if (child) child = CityFacA_DialogBoxCtorBasic(child, self + 3, CityFacA_PassMachineGetResHandle(self + 3, 0));
        self[10] = (int)child;
        if (self[10]) {
            CityFacA_DialogBoxSetSelection(OV_VPTR(self[10]), 7);
            CityFacA_DialogBoxAddOption(OV_VPTR(self[10]), 0);
        }
        break;
    case 7:
        child = HeapSys_AllocSmall(364);
        if (child) child = CityFacA_DialogBoxCtorBasic(child, self + 3, CityFacA_PassMachineGetResHandle(self + 3, 0));
        self[10] = (int)child;
        if (self[10]) {
            CityFacA_DialogBoxSetSelection(OV_VPTR(self[10]), 6);
            CityFacA_DialogBoxAddOption(OV_VPTR(self[10]), 0);
        }
        break;
    case 8:
        child = HeapSys_AllocSmall(364);
        if (child) child = CityFacA_DialogBoxCtorBasic(child, self + 3, CityFacA_PassMachineGetResHandle(self + 3, 0));
        self[10] = (int)child;
        if (self[10]) {
            if (self[18]) {
                CityFacA_DialogBoxSetText(OV_VPTR(self[10]), OV_PTR(const char *, self[18]));
                CityFacA_DialogBoxAddOption(OV_VPTR(self[10]), 0);
            }
        }
        break;
    case 9:
        break;
    }
}
#ifdef __cplusplus
}
#endif
