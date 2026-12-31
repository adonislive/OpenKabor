#include <string.h>  // _strnicmp (the real C runtime header)
#include "EQMisc.h"   // _EverQuestinfo, g_EverQuestinfo; allowslashcommand 0x004f3cbb

// 0x004fd3da /attack
// cdecl, 2 params (EQPlayer* unused, char* commandArgs)

#include "StringTable.h"
extern "C" int g_0x00798540;   // g_HWnd / g_EverQuestinfo (EQMisc.h): the int at 0x00798540, which also starts the _EverQuestinfo object





class EQPlayer;   // Mac / PPC parameter type of do_attack
// 0x004fd3da
void do_attack(EQPlayer* unused, char* commandArgs)
{
    if (!allowslashcommand())
        return;

    if (_strnicmp(commandArgs, g_pStringTable->getString(STR_OFF, 0), 3) == 0) {  // 0x007f9490; 0x005d6660; 0x00550efe
        g_EverQuestinfo.SetAutoAttack(0);
    } else if (_strnicmp(commandArgs, g_pStringTable->getString(STR_ON, 0), 2) == 0) {  // 0x007f9490; 0x005d6660; 0x00550efe
        g_EverQuestinfo.SetAutoAttack(1);
    } else {
        g_EverQuestinfo.SetAutoAttack(g_EverQuestinfo.AutoAttack == 0);   // 0x007f6ffe, 0x00798540
    }
}
