// 0x005214b6 EQSwitch::get_switch: the switch whose Actor is the argument (Mac get_switch(T3D_tagACTORINSTANCE*), PPC
// the same slot; our earlier name EQSwitch_FindSwitchByZCoordinate, a free __stdcall function its caller reached through
// a member-pointer union with the list head in ECX)
#include "EQSwitch.h"
EQSwitch* EQSwitch::get_switch(T3D_tagACTORINSTANCE* actor)   // 0x005214b6
{
    EQSwitch* node = g_pSwitchList;
    while (node) {
        if ((int)actor == node->Actor)
            return node;
        node = node->Next;
    }
    return 0;
}
