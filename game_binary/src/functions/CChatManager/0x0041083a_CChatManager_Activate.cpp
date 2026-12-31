
// 0x0041083a CChatManager::Activate

#include "CXWnd.h"
#include "CChatWindow.h"


#include "CChatManager.h"
void CChatManager::Activate()   // 0x0041083a
{
    for (int i = 0; i < ChatWindowCount; i++) {
        if (ChatWindows[i]) {
            ChatWindows[i]->Show(1, 1); // 0x00572310
        }
    }
    Activated = 1;
}
