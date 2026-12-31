#include "EQPlayer.h"

// 0x004f6973 /cheer

#include "CEverQuest.h"


#include "StringTable.h"



class EQPlayer;   // Mac / PPC parameter type of do_cheer
// 0x004f6973
void do_cheer(EQPlayer* unused, char* command_text)
{
    char buffer[0x840];
    EQPlayer* cp = g_pControlledPlayer;
    if ((char)cp->StandingState == 100) {
        if ((cp->MovementSpeed < 0.0f ? -cp->MovementSpeed : cp->MovementSpeed) < 0.1f) {
            char* result = g_pEverQuest->GrabFirstWord(command_text, buffer); // 0x00545aae
            g_pEverQuest->send_social(0xd, buffer, result); // 0x00532ddd
            return;
        }
    }
    char* msg = g_pStringTable->getString(STR_YOU_MUST_STAND_UP_AND_BE, 0); // 0x007f9490; 0x00550efe
    g_pEverQuest->dsp_chat(msg); // 0x005380fd
}
