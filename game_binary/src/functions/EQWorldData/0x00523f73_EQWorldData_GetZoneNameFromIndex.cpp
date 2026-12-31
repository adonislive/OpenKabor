
// 0x00523f73 EQWorldData::GetZoneNameFromIndex
#include <string.h>  // strcpy (the real C runtime header)
#include "EQWorldData.h"
#include "EQZoneInfo.h"
bool EQWorldData::GetZoneNameFromIndex(int z, char* buf) const   // 0x00523f73
{
    EQZoneInfo* d; if(z<=0||z>1000) d=0; else d=Zones[z];
    bool ret = 0;
    if(d) { strcpy(buf, d->ShortName); ret = 1; }  // 0x005c63c0
    return ret; }
