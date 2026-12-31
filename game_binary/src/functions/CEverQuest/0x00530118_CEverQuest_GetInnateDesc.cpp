
// 0x00530118 CEverQuest_GetInnateDesc
extern "C" char g_0x0062ffe0;


#include "StringTable.h"

#include "CEverQuest.h"
char* CEverQuest::GetInnateDesc(short innateId)   // 0x00530118
{
    switch (innateId) {
    case 1:  return g_pStringTable->getString(STR_AWARENESS, 0); // 0x007f9490; 0x00550efe
    case 2:  return g_pStringTable->getString(STR_BASH_DOOR, 0); // 0x007f9490; 0x00550efe
    case 3:  return g_pStringTable->getString(STR_BREATHE_FIRE, 0); // 0x007f9490; 0x00550efe
    case 4:  return g_pStringTable->getString(STR_HARMONY, 0); // 0x007f9490; 0x00550efe
    case 5:  return g_pStringTable->getString(STR_HARM_TOUCH, 0); // 0x007f9490; 0x00550efe
    case 6:  return g_pStringTable->getString(STR_INFRAVISION, 0); // 0x007f9490; 0x00550efe
    case 7:  return g_pStringTable->getString(STR_LAY_HANDS, 0); // 0x007f9490; 0x00550efe
    case 8:  return g_pStringTable->getString(STR_LORE_INNATE, 0); // 0x007f9490; 0x00550efe
    case 9:  return g_pStringTable->getString(STR_NO_BASH, 0); // 0x007f9490; 0x00550efe
    case 10: return g_pStringTable->getString(STR_REGENERATION, 0); // 0x007f9490; 0x00550efe
    case 11: return g_pStringTable->getString(STR_SLAM, 0); // 0x007f9490; 0x00550efe
    case 12: return g_pStringTable->getString(STR_SURPRISE, 0); // 0x007f9490; 0x00550efe
    case 13: return g_pStringTable->getString(STR_ULTRAVISION, 0); // 0x007f9490; 0x00550efe
    default: return &g_0x0062ffe0;
    }
}
