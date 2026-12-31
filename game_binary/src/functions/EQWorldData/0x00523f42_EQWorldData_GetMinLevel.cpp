
// 0x00523f42 EQWorldData::GetMinLevel
#include "EQWorldData.h"
#include "EQZoneInfo.h"
int EQWorldData::GetMinLevel(int z) const   // 0x00523f42
{
    EQZoneInfo* d; if(z<=0||z>1000) d=0; else d=Zones[z];
    if(!d) return 0; if(!(d->Flags & 0x100000)) return 0;
    return d->MinLevel; }
