
#include "EQWorldData.h"
#include "EQZoneInfo.h"   // the real class
// 0x00523aeb EQWorldData::AddZone
bool EQWorldData::AddZone(int p1, int zoneId, const char* p3, const char* p4, int p5, unsigned long p6, int p7, int p8)   // 0x00523aeb
{
    if (zoneId < 0 || zoneId > 1000)
        return false;
    EQZoneInfo* existing;
    if (zoneId > 0)
        existing = Zones[zoneId];
    else
        existing = 0;
    if (existing)
        return false;
    EQZoneInfo* zone = new EQZoneInfo(p1, zoneId, p3, p4, p5, p6, p7, p8);   // 0x00523fed
    Zones[zoneId] = zone;
    return zone ? true : false;
}
