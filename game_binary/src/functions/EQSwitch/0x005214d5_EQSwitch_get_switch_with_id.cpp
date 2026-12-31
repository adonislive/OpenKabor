
// 0x005214d5 EQSwitch::get_switch_with_id: it finds the switch with that SwitchId (Mac get_switch_with_id; the
// second argument is not read; old file label EQSwitch_UseSwitch, the name of UseSwitch 0x00521d91)
#include "EQSwitch.h"
EQSwitch* EQSwitch::get_switch_with_id(int id, int)   // 0x005214d5
{
    EQSwitch* node = g_pSwitchList;
    while (node) {
        if (id == (int)node->SwitchId)
            return node;
        node = node->Next;
    }
    return 0;
}
