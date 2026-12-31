
// 0x00437498 GetCustomIniFilename
// Mac (__Z20GetCustomIniFilenamev) and PPC (GetCustomIniFilename__Fv) name it as our code does. One of the Suite_EQ
// module's free functions.
#include "CEverQuest.h"

char* __cdecl GetCustomIniFilename() {   // 0x00437498
    CEverQuest* pEQ = g_pEverQuest;
    if (!pEQ->IniFilenamesReady)
        return 0;
    return pEQ->CustomIniFilename;
}
