#include "CSidlScreenWnd.h"
#include "CChatWindow.h"
#include "CChatManager.h"
// 0x00410c5a CChatManager::CreateChatWindow  (monster, __EH_prolog SEH, this=EDI /Ot)
#include "Interlocked.h"


#include "CXStr.h"

CXStr operator+(const char* lhs, const CXStr& rhs);   // 0x00408195
CXStr operator+(const CXStr& lhs, const CXStr& rhs);  // 0x004136f2


#include "StringTable.h"




#include "CXWnd.h"
void CChatManager::CreateChatWindow()   // 0x00410c5a
{
    int n = ChatWindowCount;
    int index = 1;
    for (; index < n; index++) {
        if (ChatWindows[index] == 0) goto found;
    }
    goto check_count;
found:
    if (index != -1) goto create;
check_count:
    if (n < 0x20) {
        index = n;
        n = n + 1;
        ChatWindowCount = n;
        if (index != -1) goto create;
    }
    goto do_else;
create:
    {
        CChatWindow* w = (CChatWindow*)new CChatWindow(0) /* 0x004137c9 CChatWindow.h ctor */;
        CChatWindow** slot = &ChatWindows[index];
        *slot = w;
        w->ChatMgr = this;
        (*slot)->SetWindowTextA(
            g_pStringTable->getString(STR_CHAT_WINDOW, 0) // 0x007f9490; 0x00550efe
            + CXStr(" ")   // 0x005fbefc
            + CXStr(index, 2, 0x20)
        );
        (*slot)->DefaultLang =
            ChatWindows[0]->DefaultLang;
        ((CXWnd*)((*slot)))->Show(1, 1); // 0x00572310
        ((CSidlScreenWnd*)((*slot)))->EnableIniStorage( // 0x00570250
            0xfffffeff,
            (CXStr("Chat") + CXStr(index, 2, 0x20)).operator char*()   // 0x005fc670
        );
        (*slot)->ContextMenu =
            InitContextMenu(*slot);   // 0x0041179c
        return;
    }
do_else:
    ((CChatWindow*)(ChatWindows[0]))->AddOutputText( // 0x004139a2
        CXStr(g_pStringTable->getString(STR_CANNOT_CREATE_ANY_MORE_CHAT_WINDOWS, 0)), // 0x007f9490; 0x00550efe
        0xd
    );
}
