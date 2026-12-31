#include "EQMisc.h"   // StartWorldDisplayZoneIndex
extern int g_0x007b9648; // best guess: EQ_ZONE_ID

// 0x005263a1 CEverQuest::GetMaxLightRadius

#include "CEverQuest.h"
float CEverQuest::GetMaxLightRadius()   // 0x005263a1
{
    switch (StartWorldDisplayZoneIndex) {   // 0x007b9648
    case 0x79:
        return 25.0f;   // 0x005e8554
    case 0x9e:
        return 100.0f;   // 0x005e853c
    default:
        return 1.0e+04f;   // 0x005e8564
    }
}
