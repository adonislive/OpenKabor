extern "C" int LoadIntFromUIIniFile(int, int, int);   // 0x0043756d

// 0x005a1370 CXWndManager::GetGlobalFadeToAlpha (Mac, MMOBUGS EQClasses.h:5120 unsigned char GetGlobalFadeToAlpha() const): the UI ini file's "Main" / "GlobalFadeToAlpha", 128 if
// unset (LoadIntFromUIIniFile 0x0043756d)
#include "CXWndManager.h"
// Left on purpose (measured): 2 hard-coded addresses below stay a number -- written by name, the build reads 0 of 4 (the link keeps another copy of CXStr::Empty, 0x570af0 -> 0x57f550).
#pragma optimize("t", on)   // eqgame compiled this function /Ot (16-byte aligned, 0x90-padded)
unsigned char CXWndManager::GetGlobalFadeToAlpha() const {   // 0x005a1370
    return LoadIntFromUIIniFile(0x6044c0, 0x62b530, 0x80);   // 0x0043756d
}
