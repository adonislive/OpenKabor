
// 0x00523e49 EQWorldData::GetFullZoneName
extern "C" char* __cdecl strcpy(char*, const char*);  // 0x005c63c0 _strcpy (the library_names.h prototype)
#include "StringTable.h"
#pragma optimize("y", off)
#include "EQWorldData.h"
#include "EQZoneInfo.h"
#include "EQMisc.h"   // strncpy_terminated 0x004ef43b
extern "C" char string_UnknownZone[];   // 0x00611210
void EQWorldData::GetFullZoneName(int zoneId, char* buf)   // 0x00523e49
{
    char* b = buf;
    strcpy(b, string_UnknownZone);  // 0x005c63c0; 0x00611210
    EQZoneInfo* zoneInfo;
    if(zoneId <= 0 || zoneId > 1000) {
        zoneInfo = 0;
    } else {
        zoneInfo = Zones[zoneId];
    }
    if(zoneInfo) {
        int nameId = zoneInfo->NameStringId;
        if(nameId) {
            *((char*)&buf + 3) = 0;
            char* str = g_pStringTable->getString(nameId, (bool*)((char*)&buf + 3));  // 0x00550efe (0x007f9490)
            if(*((char*)&buf + 3)) {
                strncpy_terminated(b, str, 0x4F);   // 0x004ef43b
                return;
            }
        }
        strcpy(b, zoneInfo->LongName);  // 0x005c63c0
    }
}
#pragma optimize("", on)
