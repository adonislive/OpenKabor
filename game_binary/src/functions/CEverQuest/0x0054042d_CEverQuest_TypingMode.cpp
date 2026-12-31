#include "EQ_TextIO.h"
#include "EQPlayer.h"
// 0x0054042d CEverQuest_TypingMode (Mac, PPC, MMOBUGS EQClasses.h:1706; our earlier name UI_ChatInputCheck, from a Zeal
// game_functions.h handle): which keyboard mode the game is in -- typing in the chat line or not, or a window taking the keys
// int CEverQuest::TypingMode(void), member function, ECX=this, no stack args

extern "C" unsigned char g_0x008092d8;   // is_new_ui
extern "C" char g_0x0079856c;   // InChatMode
#include "EQ_Main.h"

#include "CEverQuest.h"
#include "EQMisc.h"   // g_bNewUI
int CEverQuest::TypingMode()   // 0x0054042d
{
    if (g_bNewUI != 0) {
        return g_0x0079856c ? 0 : 2;
    }
    EQ_Main* eqMain = g_pEQMain;
    int bChat = 0;
    int notTyping = 0;
    if (eqMain != 0) {
        if (eqMain->KeymapEditIndex != 0
            || (g_pTextIO != 0 && g_pTextIO->InputActive != 0)
            || (eqMain->InspectActive != 0 && (unsigned short)eqMain->InspectSpawnId == g_pSelf->SpawnId)
            || eqMain->CurrentScreen > 6
            || eqMain->Unknown98B84 != 0
            || eqMain->SocialEditOpen != 0) {
            bChat = 1;
        }
        if (g_0x0079856c == 0) {
            notTyping = 1;
        }
        int result;
        if (bChat && notTyping) { result = 1; goto done; }
        if (notTyping) { result = 2; goto done; }
        if (bChat) { result = 3; goto done; }
        result = 0;
    done:
        return result;
    }
    return 0;
}
