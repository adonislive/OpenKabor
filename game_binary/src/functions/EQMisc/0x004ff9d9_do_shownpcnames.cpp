
// 0x004ff9d9 /shownpcnames


#include "StringTable.h"
#include "CDisplay.h"


#include "CEverQuest.h"


extern "C" int __cdecl UTF8_strnicmp(const char*, const char*, int);  // 0x00555db4; UTF8_strnicmp

class EQPlayer;   // Mac / PPC parameter type of do_shownpcnames
// 0x004ff9d9
void do_shownpcnames(EQPlayer* unused_param, char* command_text)
{
    char buffer[0x40];
    g_pEverQuest->GrabFirstWord(command_text, buffer); // 0x00545aae
    if (UTF8_strnicmp(buffer, g_pStringTable->getString(STR_OFF, 0), 3) == 0) { // 0x00555db4; 0x007f9490; 0x00550efe
        g_pEverQuest->dsp_chat("SHOWNPCNAMES *OFF*", 0x111, 1); // 0x00537f99; 0x0060db08
        g_pDisplay->TurnNPCNameSpritesOn(); // 0x004b14da
    } else {
        g_pEverQuest->dsp_chat("SHOWNPCNAMES *ON*", 0x111, 1); // 0x00537f99; 0x0060daf4
        g_pDisplay->TurnNPCNameSpritesOff(); // 0x004b14a4
    }
}
