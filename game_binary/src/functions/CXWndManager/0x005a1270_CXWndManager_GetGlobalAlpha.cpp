extern "C" int LoadIntFromUIIniFile(int, int, int);   // 0x0043756d

// 0x005a1270 CXWndManager::GetGlobalAlpha (Mac, MMOBUGS EQClasses.h:5119 unsigned char GetGlobalAlpha() const): the UI ini file's "Main" / "GlobalAlpha", 255 if
// unset (LoadIntFromUIIniFile 0x0043756d)
#include "CXWndManager.h"
// Left on purpose (measured): 2 hard-coded addresses below stay a number -- written by name, the build reads 0 of 4 (the link keeps another copy of CXStr::Empty, 0x570af0 -> 0x57f550).
#pragma optimize("t", on)   // eqgame compiled this function /Ot (16-byte aligned, 0x90-padded)
unsigned char CXWndManager::GetGlobalAlpha() const {   // 0x005a1270
    return LoadIntFromUIIniFile(0x6044c0, 0x62b524, 0xff);   // 0x0043756d
}
