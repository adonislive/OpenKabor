
// 0x00523ec1 EQWorldData::ExpansionZone
#include "EQWorldData.h"
#include "EQZoneInfo.h"
int EQWorldData::ExpansionZone(int z) const   // 0x00523ec1
{
    EQZoneInfo* d; if(z<=0||z>1000) d=0; else d=Zones[z]; if(d) return d->Expansion; return 0; }
