
// 0x00437481 GetUIIniFilename
// Mac (__Z16GetUIIniFilenamev) and PPC (GetUIIniFilename__Fv) name it as our code does; Zeal calls this address for
// the UI ini file name (game_functions.cpp:1923, 1936); MMOBUGS's eqgame.h:219 gives it as __NewUIINI, a define name.
// One of the Suite_EQ module's free functions.
#include "CEverQuest.h"

int __cdecl GetUIIniFilename() {   // 0x00437481
    CEverQuest* pEQ = g_pEverQuest;
    if (!pEQ->IniFilenamesReady)
        return 0;
    return (int)pEQ->UIIniFilename;   // its address, as this function's int result
}
