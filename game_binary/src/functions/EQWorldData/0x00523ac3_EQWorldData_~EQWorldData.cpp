#include "EQWorldData.h"
#include "EQZoneInfo.h"
// 0x00523ac3 EQWorldData::~EQWorldData
// 0x00523ac3
EQWorldData::~EQWorldData() {  // EQWorldData on the header; the compiler stores ??_7EQWorldData@@6B@ (vtable 0x005e8d6c) itself
    for (int i = 0; i < 1000; i++) {
        if (Zones[i]) { delete Zones[i]; Zones[i] = 0; }
    }
}
