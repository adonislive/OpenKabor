#include "EQPlayer.h"
#include "CRaid.h"
#include "EQ_PC.h"
#include "EQMisc.h"   // g_test_server

// 0x004f3b4f /makeraidleader
// cdecl, 2 params

extern "C" char* __cdecl EQUtil_FormatCharacterName(char*, char*, int);   // 0x00522341

class EQPlayer;   // Mac / PPC parameter type of do_makeraidleader
// 0x004f3b4f
void do_makeraidleader(EQPlayer* unused, char* targetName)
{
    EQ_PC* charInfo = g_pCharInfo;
    if (!((char)(charInfo)->Expansions & 0x08) && !g_test_server)
        return;

    char buffer[64];
    char* name;
    if (!*targetName) {
        EQPlayer* ptr = g_pTarget;
        if (ptr) {
            name = ptr->Name;
        } else {
            goto format;
        }
    } else {
format:
        EQUtil_FormatCharacterName(targetName, buffer, 64);   // 0x00522341
        name = buffer;
    }
    g_RaidInfo.SendLeadershipChange(name); // 0x0049dffc
}
