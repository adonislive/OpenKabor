#include "CChatWindow.h"
extern "C" int g_0x00799770; // language id; C, decided for this address
#include "CEditWnd.h"
#include "CStmlWnd.h"
// 0x004137c9 CChatWindow_CChatWindow - test 1
// __thiscall, RET 4, SEH __EH_prolog, vtable=0x5e44dc
// Twin: CAlarmWnd_CAlarmWnd 0x00403bc2 (337B, same 0x0056e2b0 ctor pattern)

extern "C" int g_0x0062ffe0;   // empty key bind value

#include "CXStr.h"

#include "CSidlScreenWnd.h"
#include "CControlTemplate.h"
#include "EQMisc.h"   // g_LocaleIndex



// 0x004137c9 CChatWindow::CChatWindow
CChatWindow::CChatWindow(int* parent)
    : CSidlScreenWnd((CXWnd*)parent, CXStr("ChatWindow"))   // 0x005fc6d0
{
    if (SidlPiece) {
        WindowStyleFlags |= ((CControlTemplate*)SidlPiece)->Style | 0x800;
        CreateChildren();
        CWChatInput = (CEditWnd*)GetChildItem(CXStr("CWChatInput"));   // 0x005fc6c4
        if (CWChatInput) {
            CWChatInput->WindowStyleFlags |= 0x800c0;
            CWChatInput->TextColor = -1;
            if (g_LocaleIndex == 0)
                CWChatInput->SetMaxChars(0x200); // 0x0040401c
            else
                CWChatInput->SetMaxChars(0xaa); // 0x0040401c
        }
        CWChatOutput = (CStmlWnd*)GetChildItem(CXStr("CWChatOutput"));   // 0x005fc6b4
        if (CWChatOutput) {
            CWChatOutput->MaxLines = 0x190;
            CWChatOutput->DisableRightClick = 1;
            if (g_LocaleIndex == 0) {
                CWChatOutput->BaseOffset = -2;
            }
        }
        int n = 40;
        int walkIdx = 0;
        do {
            History[walkIdx] = (const char*)&g_0x0062ffe0;
            walkIdx++;
            --n;
        } while (n != 0);
        ChannelData = -1;
        ContextMenuId = -1;
        CurrentIdx = 0;
        ScrollIdx = 0;
        IsMainWindow = 0;
        DefaultLang = 0;
        ChannelType = 8;
        ChannelName[0] = 0;
        FontSizeMember = 3;
    }
}
