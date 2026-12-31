
// 0x0057d090 CListWnd::WndNotification (Mac, MMOBUGS WndNotification(CXWnd*, unsigned int, void*); slot 33): message 6 from the
// cell edit box closes it (CloseAndUpdateEditWindow 0x0057c530); everything else goes to CXWnd's 0x00575470

#include "CListWnd.h"
#include "CEditBaseWnd.h"
#include "CEditWnd.h"

#pragma optimize("t", on)



// 0x0057d090
int CListWnd::WndNotification(CXWnd* sender, unsigned int msg, void* data)   // 0x0057d090
{
    if (sender == EditWnd && msg == 6) {
        CloseAndUpdateEditWindow();
        return 0;
    }
    return CXWnd::WndNotification(sender, msg, data);   // 0x00575470
}
