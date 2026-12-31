#include "EQ_CharCreateS.h"
#include "EQ_CharSelS.h"

// 0x00537f34 CEverQuest::dsp_chat_input

#include "EQ_TextIO.h"
#include "CEverQuest.h"
void CEverQuest::dsp_chat_input()   // 0x00537f34
{
    int doIt = 0;
    if (!g_pCharCreateS && !g_pCharSelS) {
        doIt = 1;
    } else if (g_pEverQuest->GameState == 5) {
        doIt = 1;
    }
    if (doIt) {
        if (g_pTextIO) {
            g_pTextIO->dsp_input(InputBuffer); // 0x0049a6db
        }
    }
}
