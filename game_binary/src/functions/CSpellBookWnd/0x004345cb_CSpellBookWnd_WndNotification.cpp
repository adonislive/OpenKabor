#include "CSidlScreenWnd.h"
#include "CXWndManager.h"
#include "CSpellBookWnd.h"
// 0x004345cb CSpellBookWnd_WndNotification




int CSpellBookWnd::WndNotification(CXWnd* sender, unsigned int msg, void* data)   // 0x004345cb
{
    if (0) {
L_end:
        return 1;
    }

    if (msg == 1) {
        if ((int)sender == (int)DoneButton) {
            Deactivate();
            return 1;
        }
        do {
            if (((unsigned char)(g_pCXWndManager->GetKeyboardFlags() >> 2) & 1) == 0) { // 0x00809db4; 0x0059e6f0
                if (0) {
L_e0:
                    TurnToPage(SpellBookIndex - 2); // 0x004352c8
                    return 1;
                }
                if ((int)sender == (int)PageUpButton) {
                    TurnToPage(SpellBookIndex + 2); // 0x004352c8
                    return 1;
                }
                if ((int)sender == (int)PageDownButton) {
                    goto L_e0;
                }
                for (int i = 0; i < 16; i++) {
                    if ((int)sender == (int)Spell[i]) {
                        HandleLeftClickOnSpell(i);   // 0x0043472e
                        return 1;
                    }
                }
                goto base;
            }
            DisplaySpellInfo(sender); // 0x00435234
        } while (0);
        return 1;
    }
    else if (msg == 0x17) {
        DisplaySpellInfo(sender); // 0x00435234
        goto L_end;
    }
    else if (msg == 0x19) {
        DisplaySpellInfo(sender); // 0x00435234
        goto L_end;
    }
    else if (msg == 3) {
        for (int i = 0; i < 16; i++) {
            if ((int)sender == (int)Spell[i]) {
                HandleRightClickOnSpell(i); // 0x004347a1
                return 1;
            }
        }
    }
base:
    return CSidlScreenWnd::WndNotification((CXWnd*)((int)sender), msg, data); // 0x0056e920
}
