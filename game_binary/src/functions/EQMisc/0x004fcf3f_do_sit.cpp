
// 0x004fcf3f /sit


#include "StringTable.h"


#include "CEverQuest.h"
#include "EQMisc.h"   // allowslashcommand 0x004f3cbb
#include "EQPlayer.h"

extern "C" int __cdecl UTF8_strnicmp(const char*, const char*, int);  // 0x00555db4; UTF8_strnicmp

class EQPlayer;   // Mac / PPC parameter type of do_sit
// 0x004fcf3f
void do_sit(EQPlayer* playerObject, char* commandArgs)
{
    if (!allowslashcommand())
        return;

    if (UTF8_strnicmp(commandArgs, g_pStringTable->getString(STR_OFF, 0), 3) == 0) { // 0x00555db4; 0x007f9490; 0x00550efe
        if ((char)playerObject->StandingState != 0x6e)
            return;
        g_pEverQuest->Sit(); // 0x00530bd1
    }
    else {
        g_pEverQuest->Sit(); // 0x00530bd1
    }
}
