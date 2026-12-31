
// 0x00546081 CEverQuest::MoveToZone (by zone index)
#include "CEverQuest.h"
#include "EQWorldData.h"
void CEverQuest::MoveToZone(int zoneId, char* debugMsg, int arg3, int arg4)   // 0x00546081
{
    char buf[32];
    g_pEQWorldData->GetZoneNameFromIndex(zoneId, buf); // 0x00523f73
    MoveToZone_2(buf, debugMsg, arg3, arg4);   // 0x005460b5
}
