#include "CRaid.h"
#include "EQ_PC.h"
#include "EQMisc.h"   // g_test_server

// 0x004f3c2b /setloottype
// Merged with do_setloottype (0x004f3c4b) - no external callers, fall-through

class EQPlayer;   // Mac / PPC parameter type of do_setloottype
// 0x004f3c2b
void do_setloottype(EQPlayer* unused, char* loottype)
{
    if (!(*(&g_pCharInfo->Expansions) & 8) && g_test_server == 0)
        return;
    g_RaidInfo.SetLootType(loottype); // 0x0049e131
}
