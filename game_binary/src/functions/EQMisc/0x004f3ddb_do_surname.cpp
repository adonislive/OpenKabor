
// 0x004f3ddb /surname
// __cdecl(int unused, char* surnameInput) -> void

#include <string.h>  // strlen (the real C runtime header)
#include "StringTable.h"

#include "CEverQuest.h"
#include "EQ_PC.h"


char* __cdecl UTF8_truncate(char* str, int maxLen);   // definer's C++ declaration; 0x0055601a

class EQPlayer;   // Mac / PPC parameter type of do_surname
// 0x004f3ddb
void do_surname(EQPlayer* unused, char* surnameInput)
{
    char processed[0x20];
    int zero = 0;

    if (g_pCharInfo->LastName[0] != zero) {
        g_pEverQuest->dsp_chat(g_pStringTable->getString(STR_SURNAME_EXISTS, (bool*)(zero)), 0xf, 1); // 0x007f9490; 0x00550efe ; 0x00537f99
        return;
    }
    if (g_pCharInfo->Level < 0x14) {
        g_pEverQuest->dsp_chat(g_pStringTable->getString(STR_SURNAME_LEVEL, (bool*)(zero)), 0xf, 1); // 0x007f9490; 0x00550efe ; 0x00537f99
        return;
    }
    if (*surnameInput == zero) {
        g_pEverQuest->dsp_chat(g_pStringTable->getString(STR_PROPER_FORMAT_IS_SURNAME_NAMEHERE, (bool*)(zero)), 0xf, 1); // 0x007f9490; 0x00550efe ; 0x00537f99
        return;
    }
    if (((int)strlen(surnameInput)) > 0x1f) {  // 0x005c69d0
        g_pEverQuest->dsp_chat(g_pStringTable->getString(STR_THE_SURNAME_YOU_HAVE_ENTERED_IS, (bool*)(zero)), 0xf, 1); // 0x007f9490; 0x00550efe ; 0x00537f99
        return;
    }

    g_pEverQuest->GrabFirstWord2(surnameInput, processed, 0x14); // 0x00545b0f
    UTF8_truncate(processed, 0x1f);   // 0x0055601a
 // UTF8_truncate
    ((int)strlen(processed));  // 0x005c69d0
    g_pEverQuest->Surname(processed); // 0x0053d8de
}
