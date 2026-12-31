extern int g_0x007f95bc; // CampToDesktopBoolean

// 0x004fd311 /camp
// cdecl, 2 params (EQPlayer* unused, char* command_args)
// Calls allowslashcommand, getString, strnicmp, then tail-calls Camp


#include "StringTable.h"


#include "CEverQuest.h"
#include "EQMisc.h"   // allowslashcommand 0x004f3cbb

extern "C" int __cdecl UTF8_strnicmp(const char*, const char*, int);  // 0x00555db4; UTF8_strnicmp

class EQPlayer;   // Mac / PPC parameter type of do_camp
// 0x004fd311
void do_camp(EQPlayer* unused, char* commandArgs)
{
    if (!allowslashcommand())
        return;

    g_0x007f95bc = 0;

    if (UTF8_strnicmp(commandArgs, g_pStringTable->getString(STR_DESK, 0), 4) == 0) { // 0x00555db4; 0x007f9490; 0x00550efe
        g_0x007f95bc = 1;
    }
    else if (UTF8_strnicmp(commandArgs, g_pStringTable->getString(STR_SERVER, 0), 4) == 0) { // 0x00555db4; 0x007f9490; 0x00550efe
        g_0x007f95bc = 2;
    }

    g_pEverQuest->Camp(); // 0x00530c7b
}
