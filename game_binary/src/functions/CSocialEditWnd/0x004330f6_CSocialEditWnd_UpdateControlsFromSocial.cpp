#include "CXWnd.h"
#include "CSocialEditWnd.h"
#include "CEditWnd.h"
// 0x004330f6 CSocialEditWnd_UpdateControlsFromSocial

#include "Interlocked.h"

#include "EQMisc.h"   // EQSOCIAL, g_Socials

#include "CXStr.h"

#define VF virtual void
#undef VF


#pragma optimize("y", off)
void CSocialEditWnd::UpdateControlsFromSocial()   // 0x004330f6
{
    CXStr str(g_Socials[SocialLine + SocialPage * 0xc].Name);
    str.SetEncoding(1);

    if ((CXWnd*)NameInput) {
        ((CXWnd*)NameInput)->SetWindowTextA(str);
    }

    int line = 0;
    for (int i = 0; i < 0x500; i += 0x100, line++) {
        if (LineInput[line]) {
            LineInput[line]->SetWindowTextA(g_Socials[SocialLine + SocialPage * 0xc].Line[0] + i);   // Left on purpose (measured): the line by its byte offset, as the loop steps it; as Line[line] the object's first code section is 294 bytes, not 290
        }
    }

    char keyByte = g_Socials[SocialLine + SocialPage * 0xc].Color;
    SelectedIndex = (int)keyByte;
    ClickedTextColorButton((int)keyByte); // 0x004330a4
}
#pragma optimize("", on)
