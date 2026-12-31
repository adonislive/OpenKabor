#include "CSocialEditWnd.h"
#include "CCursorAttachment.h"
#include "CXWnd.h"
extern "C" unsigned char g_0x007f67f8[];   // container of the data around 0x007f67f8
#include "EQMisc.h"   // g_CurrentSocial
extern int g_0x00605438; // CurrentSocial
#include "CActionsWnd.h"
#include "CButtonWnd.h"

// 0x00403a68 CActionsWnd_SocialsPageWndNotification
// __thiscall(CXWnd* sender, unsigned int type, void* data) RET 0xC, returns int

#include "CXStr.h"

#define VF virtual void
#undef VF





int CActionsWnd::SocialsPageWndNotification(CXWnd* sender, unsigned int type, void* data)   // 0x00403a68
{
    int result = -1;
    if (sender == SocialPageRightButton && type == 1) {
        if (++g_SocialPage >= 10)   // 0x007f67f9
            g_SocialPage = 0;   // 0x007f67f9
        ((CXWnd*)CurrentSocialPageLabel)->SetWindowTextA(CXStr(g_SocialPage + 1, 2, 0x20));   // 0x007f67f9
        result = 0;
    }
    else if (sender == SocialPageLeftButton && type == 1) {
        if (--g_SocialPage < 0)   // 0x007f67f9
            g_SocialPage = 9;   // 0x007f67f9
        ((CXWnd*)CurrentSocialPageLabel)->SetWindowTextA(CXStr(g_SocialPage + 1, 2, 0x20));   // 0x007f67f9
        result = 0;
    }
    else {
        int i = 0;
        do {
            if (sender == SocialButton[i]) {
                if (type == 1) {
                    g_CurrentSocial = (g_SocialPage * 12 + i) * 8;   // 0x00605438; 0x007f67f9
                } else if (type == 3) {
                    g_pSocialEditWnd->Activate(g_SocialPage * 12 + i);   // 0x007f67f9; 0x00432e1f
                } else if (type == 0x16) {
                    if (g_pCursorAttachment->IsOkToActivate(4)) { // 0x00419444
                        g_pCursorAttachment->Activate(0, 4, g_SocialPage * 12 + i, -1);   // 0x007f67f9; 0x00418abb
                    }
                }
                result = 0;
            }
            i++;
        } while (i < 12);
    }
    return result;
}
