
// 0x0052d7f2 CEverQuest_GetItemClassDesc
extern "C" int g_0x0062ffe0;


#include "StringTable.h"



#include "CEverQuest.h"
char* CEverQuest::GetItemClassDesc(short itemClass)   // 0x0052d7f2
{
    switch (itemClass) {
    case 0x17: return g_pStringTable->getString(STR_WIND_INSTRUMENTS, 0); // 0x007f9490; 0x00550efe
    case 0x18: return g_pStringTable->getString(STR_STRINGED_INSTRUMENTS, 0); // 0x007f9490; 0x00550efe
    case 0x19: return g_pStringTable->getString(STR_BRASS_INSTRUMENTS, 0); // 0x007f9490; 0x00550efe
    case 0x1a: return g_pStringTable->getString(STR_PERCUSSION_INSTRUMENTS, 0); // 0x007f9490; 0x00550efe
    case 0x32: return g_pStringTable->getString(STR_SINGING, 0); // 0x007f9490; 0x00550efe
    case 0x33: return g_pStringTable->getString(STR_ALL_INSTRUMENT_TYPES, 0); // 0x007f9490; 0x00550efe
    default: return (char*)&g_0x0062ffe0;
    }
}
