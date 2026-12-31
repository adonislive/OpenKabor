#include "EQ_Requestor.h"
#include "CDisplay.h"
#include "EQ_PC.h"
// 0x0052f29f CEverQuest_GuildDelete
#include <stdio.h>  // sprintf (the real C runtime header)
extern "C" unsigned char g_0x008092d8;
class CConfirmationDialog;


#include "StringTable.h"

#include "CEverQuest.h"
#include "CConfirmationDialog.h"
#include "EQMisc.h"   // g_bNewUI
void CEverQuest::GuildDelete()   // 0x0052f29f
{
    if (g_pCharInfo->GuildStatus < 2) {
        dsp_chat(
            (char*)(int)g_pStringTable->getString(STR_YOU_ARE_NOT_THE_GUILD_LEADER, 0), 0x111, 1); // 0x007f9490; 0x00550efe
        return;
    }
    if (g_bNewUI) {
        if (g_pConfirmationDialog->Activated) return;   // 0x0063d5d4
        g_pConfirmationDialog->Activate(0x17, 0x4e20,   // 0x0063d5d4; 0x00415a80
            (char*)(int)g_pStringTable->getString(STR_ARE_YOU_SURE_YOU_WISH_TO_DELETE, 0)); // 0x007f9490; 0x00550efe
    } else {
        g_pRequestor->RequestType = 0x17;
        g_pRequestor->Activate();
        g_pRequestor->ExpireTime = g_pDisplay->GameTimeMs + 0x4e20;
        sprintf(g_pRequestor->Message,  // 0x005c5f6c
            (char*)(int)g_pStringTable->getString(STR_ARE_YOU_SURE_YOU_WISH_TO_DELETE, 0)); // 0x007f9490; 0x00550efe
    }
}
