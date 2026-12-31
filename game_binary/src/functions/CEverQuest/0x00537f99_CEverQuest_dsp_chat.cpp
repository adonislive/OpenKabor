#include "EQ_CharCreateS.h"
#include "EQ_CharSelS.h"
#include <string.h>  // strlen (the real C runtime header)
#include "EQMisc.h"   // is_logging_enabled
// 0x00537f99 CEverQuest::dsp_chat
// Mac __ZN10CEverQuest8dsp_chatEPKcsb, PPC dsp_chat__10CEverQuestFPCcsb, MMOBUGS CEverQuest__dsp_chat (Zeal hooks it as PrintChat,
// its own name for the call). The old label and file name were print_chat_dsp_chat.
// __thiscall, RET 12 (3 stack params), this=ESI, __EH_prolog SEH (local CXStr dtor)

#include "CXStr.h"
#include "EQ_TextIO.h"

#include "CChatManager.h"



class CEverQuest;
extern "C" unsigned char g_0x008092d8;     // is_new_ui

void __cdecl ConvertItemTags(CXStr& str, char flag);   // definer's C++ declaration; 0x00502322
void __cdecl eqlog(const char* msg);   // definer's C++ declaration; 0x005240dc


#include "CEverQuest.h"
void CEverQuest::dsp_chat(const char* text, short channel, bool flag)   // 0x00537f99
{
    if (strlen(text) < 1) return;  // 0x005c69d0
    if (g_pCharCreateS || g_pCharSelS) {
        if (g_pEverQuest->GameState != 5) return;
    }
    DoPercentConvert((char*)text, 0);
    CXStr str;
    if (g_bNewUI) {
        str = CChatManager::MakeSTMLSafe(CXStr(text));   // 0x004111c6; CXStr::operator=(const CXStr&) 0x00576140
    } else {
        str = text;   // CXStr::operator=(const char*) 0x00576190
    }
    ConvertItemTags(str, g_bNewUI);   // 0x00502322
    if (g_bNewUI) {
        if (g_pChatManager) {   // 0x0063d5d0
            if (channel == 0x14) channel = 0xa;
            g_pChatManager->AddText(str, channel);   // 0x0063d5d0; 0x0041115f
        }
    } else {
        if (g_pTextIO) {
            if (g_ScreenMode == 2 && channel == 0x14) channel = 0xa;
            g_pTextIO->add_text(((CXStr*)(&str))->operator char*(), channel, 1); // 0x0049ba35 ; 0x00577e80
        }
    }
    if (is_logging_enabled == 1 && flag == 1) {
        eqlog(text);   // 0x005240dc
    }
}
