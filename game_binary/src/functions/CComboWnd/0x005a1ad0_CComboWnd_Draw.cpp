#include "CComboWnd.h"
// 0x005a1ad0 CComboWnd::Draw (Mac, MMOBUGS)

extern "C" char g_0x0062ffe0[];

void __cdecl TRACE_MESSAGE(const char*, ...);   // 0x005a8e00

#pragma optimize("t", on)

#include "CXWnd.h"
#include "CTextureAnimation.h"
struct CXRect_cd { int x1, y1, x2, y2; };

#include "CXStr.h"
#include "CListWnd.h"





#include "CTextureFont.h"
// 0x005a1ad0 (the real virtual, so the vtable slot reaches it)
int CComboWnd::Draw()   // 0x005a1ad0
{
    int result = -1;
    int draw_result;

    CXRect clip = GetClientClipRect(); // 0x00574c10
    struct { CXRect_cd btn, text; } rects;

    (this->*(CXRect* (CComboWnd::*)(CXRect*))&CComboWnd::GetTextRect)((CXRect*)(&rects.text)); // 0x005a1970 by value, called in its out-pointer form

    int sel = ListWnd->GetCurSel();
    CXStr text;

    if (sel >= 0) {
        text = ListWnd->GetItemText(sel, 0);
    }

    int color;
    if (IsEnabled) color = TextColor;
    else color = (int)0xff808080;

    FontPointer->DrawWrappedText(text, *(CXRect*)&rects.text, clip, color, 1, 0);   // 0x005a4a30

    (this->*(CXRect* (CComboWnd::*)(CXRect*))&CComboWnd::GetButtonRect)((CXRect*)(&rects.btn)); // 0x005a1910 by value, called in its out-pointer form

    CTextureAnimation* anim;
    if (ListWnd->IsVisible != 0) {
        anim = (CTextureAnimation*)ButtonTemplate.Pressed;
        if (anim == 0) goto success;
    } else if (IsEnabled != 0) {
        anim = (CTextureAnimation*)ButtonTemplate.Normal;
        if (anim == 0) goto success;
    } else {
        anim = (CTextureAnimation*)ButtonTemplate.Disabled;
        if (anim == 0) goto success;
    }

    draw_result = anim->Draw(*(CXRect*)&(rects.btn), clip, -1, 0xff000000); // 0x00596140
    if (draw_result < 0) {
        TRACE_MESSAGE("%s at: %s, %d\n", g_0x0062ffe0, "C:\\EverQuest\\Suite\\Suite\\ComboWnd.cpp", 0xd5);   // 0x005a8e00; 0x0062a790; 0x0062b544
        goto end;
    }

success:
    result = 0;
end:
    return result;
}
#pragma optimize("", on)
