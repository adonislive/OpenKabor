#include "CCursorAttachment.h"
#include "CSpellBookWnd.h"
#include "CItemDisplayWnd.h"
#include "CCastSpellWnd.h"
// 0x0040a32a CCastSpellWnd_WndNotification  -- v5: for-loops (CBuffWindow twin form)






#include "CXWndManager.h"
#include "CSidlScreenWnd.h"
int CCastSpellWnd::WndNotification(CXWnd* sender, unsigned int msg, void* data)   // 0x0040a32a
{
    if (msg == 1) {
        if ((unsigned char)(g_pCXWndManager->GetKeyboardFlags() >> 2) & 1) { // 0x00809db4; 0x0059e6f0
            HandleSpellInfoDisplay((int)sender); // 0x0040a480
            return 0;
        }
        if ((int)sender == (int)SpellBook) {
            if (g_pSpellBookWnd->Activated == 0)
                g_pSpellBookWnd->Activate();   // 0x0043441f
            else
                g_pSpellBookWnd->Deactivate();
            return 0;
        }
        for (int i = 0; i < 8; i++) {
            if ((int)sender == (int)Spell[i]) {
                HandleSpellLeftClick(i); // 0x0040a4f5
                return 0;
            }
        }
    }
    else if (msg == 3) {
        for (int i = 0; i < 8; i++) {
            if ((int)sender == (int)Spell[i]) {
                HandleSpellRightClick(i); // 0x0040a5f5
                return 0;
            }
        }
    }
    else if (msg == 0x16) {
        if ((int)sender == (int)SpellBook) {
            if (g_pCursorAttachment->IsOkToActivate(5)) // 0x00419444
                (g_pCursorAttachment)->Activate(0, 5, 0xa, -1);
            return 0;
        }
        for (int i = 0; i < 8; i++) {
            if ((int)sender == (int)Spell[i]) {
                if (g_pCursorAttachment->IsOkToActivate(9)) { // 0x00419444
                    g_pCursorAttachment->Activate(0, 9, i, -1);
                    return 0;
                }
                break;
            }
        }
    }
    else if (msg == 0x17) {
        HandleSpellInfoDisplay((int)sender); // 0x0040a480
        return 0;
    }
    else if (msg == 0x19 && g_pItemDisplayWnd->IsActivated != 0) {
        g_pItemDisplayWnd->Deactivate();
        return 0;
    }
    return ((CSidlScreenWnd*)(this))->CSidlScreenWnd::WndNotification(sender, msg, data); // 0x0056e920
}
