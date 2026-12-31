#include "EQ_CharCreateS.h"
#include "EQ_CharSelS.h"

// 0x00537f6c CEverQuest::clr_chat_input
// PPC clr_chat_input__10CEverQuestFv (in this function's slot, between dsp_chat_input 0x00537f34 and dsp_chat 0x00537f99); Mac
// has no such name. Ours was InterpretCmd2, a numbered stand-in; it empties the input and shows it again through dsp_chat_input.


#include "CEverQuest.h"
void CEverQuest::clr_chat_input()   // 0x00537f6c
{
    int doIt = 0;
    if (!g_pCharCreateS && !g_pCharSelS) {
        doIt = 1;
    } else if (g_pEverQuest->GameState == 5) {
        doIt = 1;
    }
    if (doIt) {
        InputBuffer[0] = 0;
        dsp_chat_input();
    }
}
