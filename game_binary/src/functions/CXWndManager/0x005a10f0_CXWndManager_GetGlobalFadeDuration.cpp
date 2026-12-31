extern "C" int LoadIntFromUIIniFile(int, int, int);   // 0x0043756d

// 0x005a10f0 CXWndManager::GetGlobalFadeDuration (Mac, MMOBUGS EQClasses.h:5117 unsigned int GetGlobalFadeDuration() const): the UI ini file's "Main" / "GlobalFadeDuration", 500 if
// unset (LoadIntFromUIIniFile 0x0043756d)
#include "CXWndManager.h"
// Left on purpose (measured): 2 hard-coded addresses below stay a number -- written by name, the build reads 0 of 4 (the link keeps another copy of CXStr::Empty, 0x570af0 -> 0x57f550).
#pragma optimize("t", on)   // eqgame compiled this function /Ot (16-byte aligned, 0x90-padded)
unsigned int CXWndManager::GetGlobalFadeDuration() const {   // 0x005a10f0
    return LoadIntFromUIIniFile(0x6044c0, 0x62b500, 0x1f4);   // 0x0043756d
}
