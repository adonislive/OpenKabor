
// 0x00410c2b CChatManager_LoadChatInis
// thiscall, 0 stack params - iterates the chat windows, calls each one's LoadIniInfo (vtable +0xFC)

#include "CChatWindow.h"


#include "CChatManager.h"
void CChatManager::LoadChatInis()   // 0x00410c2b
{
    for (int i = 0; i < ChatWindowCount; i++) {
        CChatWindow* wnd = ChatWindows[i];
        if (wnd) {
            wnd->LoadIniInfo();
        }
    }
}
