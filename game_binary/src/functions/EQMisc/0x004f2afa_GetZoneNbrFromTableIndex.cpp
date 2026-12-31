
// 0x004f2afa GetZoneNbrFromTableIndex
// Mac (__Z24GetZoneNbrFromTableIndexi) and PPC (GetZoneNbrFromTableIndex__Fi) name it as our code does; the label said
// GetTeleportTableEntryByID.
// cdecl, 1 param

#include "EQMisc.h"   // tp_coords, teleport_table, num_tp_coords

extern "C" int __cdecl GetZoneNbrFromTableIndex(int teleportID)   // 0x004f2afa
{
    int count = num_tp_coords;
    tp_coords* table = teleport_table;
    for (int i = 0; i < count; i++) {
        if ((int)table[i].index == teleportID) {
            return table[i].zoneid;
        }
    }
    return -1;
}
