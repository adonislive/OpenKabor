#include "CInspectWnd.h"
#include "CEditWnd.h"

// 0x0042117c CInspectWnd::WndNotification

#include "CSidlScreenWnd.h"
int CInspectWnd::WndNotification(CXWnd* controlId, unsigned int notificationType, void* data)   // 0x0042117c
{
    if (notificationType == 6) {
        if (controlId == Edit) {
            AcceptInspectText(); // 0x004211c1
            return 0;
        }
    } else if (notificationType == 1) {
        if (controlId == DoneButton) {
            Deactivate();
            return 0;
        }
    }
    return CSidlScreenWnd::WndNotification(controlId, notificationType, data); // 0x0056e920
}
