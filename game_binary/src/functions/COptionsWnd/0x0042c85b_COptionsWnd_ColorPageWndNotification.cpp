#include "COptionsWnd.h"
// 0x0042c85b COptionsWnd_ColorPageWndNotification

#include "StringTable.h"

#pragma optimize("y", off)
#include "CColorPickerWnd.h"
#include "CConfirmationDialog.h"
int COptionsWnd::ColorPageWndNotification(CXWnd* sender, unsigned int message, void* data)   // 0x0042c85b
{
    if (message == 1) {
        int k = 0;
        int left = 0x48;
        do {
            if (sender == UserColor[k] && g_pColorPickerWnd) {   // 0x0063d62c
                g_pColorPickerWnd->Activate((int)this, UserColor[k]->TextColor);   // 0x0063d62c; 0x00414f2a
                ColorPageWidget = UserColor[k];
            }
            k++;
        } while (--left);
        if (sender == UserColorDefault && g_pConfirmationDialog) {   // 0x0063d5d4
            char* msg = g_pStringTable->getString(STR_ARE_YOU_SURE_YOU_WANT_TO, 0); // 0x007f9490; 0x00550efe
            g_pConfirmationDialog->Activate(0x21, 20000, msg); // 0x0063d5d4; 0x00415a80
        }
    }
    else if (message == 0x1e) {
        int i = 0;
        do {
            if (ColorPageWidget == UserColor[i]) {
                SaveColors(i, // 0x0042c92b
                    (unsigned char)((unsigned int)data >> 16),
                    (unsigned char)(((unsigned short)(unsigned int)data) >> 8),
                    (unsigned char)(unsigned int)data);
                ColorPageWidget = 0;
            }
            i++;
        } while (i < 0x48);
    }
    return 0;
}
#pragma optimize("", on)
