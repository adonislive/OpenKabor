
// 0x00523fa4 EQWorldData::GetIndexFromZoneName
#include <string.h>  // _stricmp (the real C runtime header)
#include "EQWorldData.h"
#include "EQZoneInfo.h"
int EQWorldData::GetIndexFromZoneName(const char* zoneName) const   // 0x00523fa4
{
    int i;
    int limit = 1000;
    i = 0;
    for(; i < limit; i++) {
        EQZoneInfo* z;
        if(i <= 0 || i > limit) z = 0;
        else z = Zones[i];
        if(z) {
            if(!_stricmp(zoneName, z->ShortName))  // 0x005ca3d0
                return z->ZoneId;
        }
    }
    return 0;
}
