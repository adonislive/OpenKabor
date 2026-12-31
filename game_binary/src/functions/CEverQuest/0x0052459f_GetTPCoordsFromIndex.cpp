// 0x0052459f GetTPCoordsFromIndex
// COMPILE_FLAGS: /O1

#include "EQMisc.h"   // tp_coords, teleport_table, num_tp_coords

extern "C" int __cdecl GetTPCoordsFromIndex(int teleportIndex, float* x, float* y, float* z, float* heading, int* zoneId)   // 0x0052459f
{
    int count = num_tp_coords;
    int i = 0;
    if (count > 0) {
        for (; i < count; i++) {
            if (teleportIndex == teleport_table[i].index) {
                *x = teleport_table[i].x;
                *y = teleport_table[i].y;
                *z = teleport_table[i].z;
                *heading = teleport_table[i].hdg;
                *zoneId = teleport_table[i].zoneid;
                return i;
            }
        }
    }
    *x = 0.0f;
    *heading = 0.0f;
    *z = 0.0f;
    *y = 0.0f;
    *zoneId = -1;
    return -1;
}
