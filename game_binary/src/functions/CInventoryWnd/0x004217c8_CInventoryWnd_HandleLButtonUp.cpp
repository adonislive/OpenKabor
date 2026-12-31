#include "EqSoundManager.h"
#include "CDisplay.h"
#include "CCursorAttachment.h"
#include "EQ_PC.h"
#include "CInventoryWnd.h"

// 0x004217c8 CInventoryWnd_HandleLButtonUp

#include "CXWnd.h"

struct GSR_stub_lbu { CXRect* CXWnd_GetScreenRect(CXRect* out); };
void __cdecl AutoInventory(EQ_PC* charInfo, EQ_Item** cursorPtr, short contextData);   // definer's C++ declaration; 0x004f0eeb

#pragma optimize("y", off)

int CInventoryWnd::HandleLButtonUp(int mouseX, int mouseY, unsigned int mouseFlags)   // 0x004217c8
{
    if ((GSR_stub_lbu*)CharacterView != 0) {
        CXRect rect = ((CXWnd*)CharacterView)->GetScreenRect(); // 0x005751c0
        unsigned int flagsHi = (*(volatile unsigned int*)&mouseFlags) >> 16;
        if (mouseX >= rect.left && mouseX < rect.right &&
            mouseY >= rect.top && mouseY < rect.bottom &&
            flagsHi != 1) {
            int mode = g_pCursorAttachment->AttachType;
            if (mode == 2) {
                if (g_pCharInfo->Inventory[0] != 0) {
                    g_pEqSoundManager->WavePlay(0x92, 0); // 0x004d518b
                }
                AutoInventory(g_pCharInfo, g_pCharInfo->Inventory, 0);   // 0x004f0eeb
 // AutoInventory
            } else if (mode == 3) {
                int amount = (int)g_pDisplay->CursorMoneyType;
                ClickedMoneyButton(amount - 1, -1); // 0x00421876
            }
        }
    }
    return 0;
}
#pragma optimize("", on)
