extern "C" unsigned char g_0x007f67f8[];   // container of the data around 0x007f67f8
#include "CSocialEditWnd.h"
#include "CActionsWnd.h"

// 0x004039f4 CActionsWnd_SocialsPageOnProcessFrame

#include "EQMisc.h"   // EQSOCIAL, g_Socials

#include "CXStr.h"


int CActionsWnd::SocialsPageOnProcessFrame()   // 0x004039f4
{
    int i = 0;
    do {
        SocialButton[i]->SetWindowTextA(g_Socials[g_SocialPage * 12 + i].Name);   // 0x007f67f9
        int colorIdx = g_Socials[g_SocialPage * 12 + i].Color;   // 0x007f67f9
        SocialButton[i]->TextColor = g_pSocialEditWnd->GetSocialTextColor(colorIdx); // 0x004330d3
        i++;
    } while (i < 12);
    return 0;
}
