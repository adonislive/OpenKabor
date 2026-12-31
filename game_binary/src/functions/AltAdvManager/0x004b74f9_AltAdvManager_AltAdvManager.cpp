
// 0x004b74f9 AltAdvManager_AltAdvManager

#include <string.h>  // memset (the real C runtime header)
#include "AltAdvEntry.h"
#include "AltAdvManager.h"

// 0x004b74f9
AltAdvManager::AltAdvManager()   // was AltAdvMgr_AA* AltAdvMgr_AA::g_0x004b74f9() returning this (a ctor returns this in EAX)
{
    memset(Abilities, 0, sizeof(Abilities));  // 0x005c6810
    for (int i = 0; i < 0xe3; i++) {
        Abilities[i] = new AltAdvEntry((short)i);   // 0x004b4c36
    }
}
