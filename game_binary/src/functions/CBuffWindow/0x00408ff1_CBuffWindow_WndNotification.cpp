#include "EQ_PC.h"
#include "CBuffWindow.h"
// 0x00408ff1 CBuffWindow_WndNotification -- real C++
// Signature: int WndNotification(CXWnd* controlId, unsigned int msg, void* data)



#include "CSidlScreenWnd.h"
#include "CXWndManager.h"

int CBuffWindow::WndNotification(CXWnd* controlId, unsigned int notificationType, void* data)   // 0x00408ff1
{
    if (notificationType == 1) {
        if (((unsigned char)(g_pCXWndManager->GetKeyboardFlags() >> 2) & 1) == 0) {   // 0x00809db4
            for (int idx = 0; idx < 15; idx++) {
                if ((int)controlId == (int)Buff[idx]) {
                    if (g_pCharInfo->IsValidAffect(idx)) {
                        g_pCharInfo->RemoveMyAffect(idx);
                    }
                    break;
                }
            }
            goto done;
        }
    } else if (notificationType != 0x17 && notificationType != 0x19) {
        goto done;
    }
    HandleSpellInfoDisplay((int)controlId);
done:
    return CSidlScreenWnd::WndNotification((CXWnd*)(int)controlId, notificationType, (void*)(int)data);   // 0x0056e920
}
