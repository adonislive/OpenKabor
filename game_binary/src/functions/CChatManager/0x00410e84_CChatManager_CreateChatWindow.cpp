#include <string.h>  // strncpy (the real C runtime header)
#include "CSidlScreenWnd.h"
#include "CChatWindow.h"
#include "CChatManager.h"
// 0x00410e84 CChatManager_CreateChatWindow
// Zeal's name at this address, with these six parameters (game_ui.h:1066-1070); Mac
// (__ZN12CChatManager16CreateChatWindowEPciiiS0_i) and PPC (CreateChatWindow__12CChatManagerFPciiiPci) have the
// same overload of CreateChatWindow() 0x00410c5a; ours: CreateChatWindow1. It creates a window in the first free slot with the given
// name, language, channels, tell target and font. Caller: the constructor 0x004100e2.
#include "Interlocked.h"


#include "CXStr.h"
CXStr operator+(const CXStr& source, const CXStr& rhs);   // 0x004136f2 (PPC operator+(const CXStr &, const CXStr &); declared here, not in CXStr.h: one more line there changes ArrayClass<CListboxColumnTemplate>::Assure 0x00580c00)

// CXStr __cdecl operator+(const CXStr& source, const CXStr& rhs); // operator+(CXStr, CXStr)   // now operator+ in CXStr.h


#include "StringTable.h"



#include "CXWnd.h"


void CChatManager::CreateChatWindow(char* name, int lang, int defChan, int chatChan, char* tt, int font)   // 0x00410e84
{
    int cnt = ChatWindowCount;
    int wi_v = -1;
    int i = 1;
    for (; i < cnt; i++) {
        if (ChatWindows[i] == 0) goto found;
    }
    goto check_count;
found:
    wi_v = i;
    if ((int)this != 1) { if (i != -1) goto LAB_alloc; } else { if (i != -1) goto LAB_alloc; }
check_count:
    if (cnt < 0x20) {
        wi_v = cnt;
        cnt = cnt + 1;
        ChatWindowCount = cnt;
        if (wi_v != -1) {
LAB_alloc:
            CChatWindow* w = (CChatWindow*)new CChatWindow(0) /* 0x004137c9 CChatWindow.h ctor */;
            int wv = wi_v;
            ChatWindows[wv] = w;
            w->ChatMgr = this;
            ChatWindows[wv]->SetWindowTextA(
                operator+(
                    operator+(   // 0x00408195
                        g_pStringTable->getString(STR_CHAT_WINDOW, 0), // 0x007f9490; 0x00550efe
                        CXStr(" ")   // 0x005fbefc
                    ),
                    CXStr(wv, 2, 0x20)
                )
            );
            ChatWindows[wv]->DefaultLang = lang;
            ChatWindows[wv]->ChannelType = defChan;
            ChatWindows[wv]->ChannelData = chatChan;
            strncpy(ChatWindows[wv]->ChannelName, tt, 0x40);  // 0x005c6f90
            ChatWindows[wv]->Show(1, 1); // 0x00572310
            ChatWindows[wv]->SetChatFont(font); // 0x00414b55
            ChatWindows[wv]->EnableIniStorage( // 0x00570250
                0xfffffeff,
                operator+(CXStr("Chat"), CXStr(wv, 2, 0x20)).operator char*()   // 0x005fc670
            );
            ChatWindows[wv]->ContextMenu = InitContextMenu(ChatWindows[wv]);   // 0x0041179c
            goto LAB_tail;
        }
    }
    ChatWindows[0]->AddOutputText(CXStr(g_pStringTable->getString(STR_CANNOT_CREATE_ANY_MORE_CHAT_WINDOWS, 0)), 0xd); // 0x007f9490; 0x00550efe ; 0x004139a2
LAB_tail:
    if (*name != '\0') {
        ChatWindows[wi_v]->SetWindowTextA(CXStr(name));
    }
}
