#include <string.h>  // strncpy (the real C runtime header)

// 0x00523fed EQZoneInfo::EQZoneInfo



#include "StringTable.h"


#include "EQZoneInfo.h"

// 0x00523fed
EQZoneInfo::EQZoneInfo(int expansion, int zoneId, const char* shortName, const char* longName, int nameStringId, unsigned long flags, int unknown198, int minLevel)
{
    Expansion = expansion;
    ZoneId = zoneId;
    NameStringId = nameStringId;
    if (nameStringId != 0) {
        char found = 0;
        const char* str = g_pStringTable->getString(nameStringId, (bool*)(&found)); // 0x007f9490; 0x00550efe
        if (found) {
            strncpy(LongName, str, 0x100);  // 0x005c6f90
        } else {
            strncpy(LongName, longName, 0x100);  // 0x005c6f90
        }
    } else {
        strncpy(LongName, longName, 0x100);  // 0x005c6f90
    }
    LongName[0x100] = 0;
    strncpy(ShortName, shortName, 0x80);  // 0x005c6f90
    ShortName[0x80] = 0;
    Flags = flags;
    Unknown198 = unknown198;
    MinLevel = minLevel;
}
