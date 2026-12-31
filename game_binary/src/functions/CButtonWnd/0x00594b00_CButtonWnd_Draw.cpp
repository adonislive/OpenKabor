#include "CTextureAnimation.h"
#include "CXWnd.h"
#include "CButtonWnd.h"
// 0x00594b00 CButtonWnd::Draw (Mac, MMOBUGS int Draw() const): draws the button. With style bit 0x40000: the background texture for
// its state (disabled, pressed and hovered, pressed, hovered, else normal), then the decal for the same state at DecalOffset /
// DecalSize. Otherwise the radio or button border (down when Checked, else up; 0x005a7400), then, when DrawTextures, the normal
// texture and decal, tinted dark grey when disabled. Then the text (CTextureFont::DrawWrappedText 0x005a4a30): yellow when
// hovered, or checked and enabled; else TextColor; grey when disabled. Returns 0, or -1 when a texture draw fails (TRACE_MESSAGE
// 0x005a8e00 with ButtonWnd.cpp's line)

#include "CXStr.h"



extern "C" int __cdecl DrawRadioBorderUp(CXRect a, CXRect b);   // four names for one function 0x005a7400 (identical code, folded)
extern "C" int __cdecl DrawButtonBorderUp(CXRect a, CXRect b);   // 0x005a7400
extern "C" int __cdecl DrawRadioBorderDown(CXRect a, CXRect b);   // 0x005a7400
extern "C" int __cdecl DrawButtonBorderDown(CXRect a, CXRect b);   // 0x005a7400
void __cdecl TRACE_MESSAGE(const char*, ...);  // 0x005a8e00; TRACE
extern "C" char g_0x0062ffe0[];

#pragma optimize("t", on)
#include "CTextureFont.h"
int CButtonWnd::Draw()   // 0x00594b00
{
    int result = -1;
    unsigned int tint = 0xffffffff;
    CXRect d3;
    CTextureAnimation* tex;
    CTextureAnimation* ta;
    int dr;
    int destX, destY, rr;
    int color;

    CXRect rect = GetClientRect();   // slot 54
    CXRect clip = GetClientClipRect(); // 0x00574c10

    int flags = WindowStyleFlags;

    d3.bottom = 0;
    d3.right = 0;
    d3.top = 0;
    d3.left = 0;

    char mouseOver;

    if ((flags & 0x40000) != 0) {
        char noTint = (IsEnabled == 0);
        char headingFlag = IsMouseOver;
        char f108v = Checked;
        if (noTint != 0) {
            tex = ButtonTemplate.Disabled;
            if (tex != 0)
                goto BA1;
            goto B97;
        } else if (f108v != 0) {
            if (headingFlag != 0) {
                tex = ButtonTemplate.PressedFlyby;
                if (tex != 0)
                    goto BA1;
            }
            tex = ButtonTemplate.Pressed;
            if (tex != 0)
                goto BA1;
            goto B97;
        } else {
            if (headingFlag != 0) {
                tex = ButtonTemplate.Flyby;
                if (tex != 0)
                    goto BA1;
            }
            goto B97;
        }
    } else {
        goto BORDER;
    }

B97:
    tex = ButtonTemplate.Normal;
    if (tex == 0)
        goto C16;

BA1:
    dr = tex->Draw(rect, clip, BGTint, 0xff000000); // 0x00596140
    if (dr < 0) {
        TRACE_MESSAGE("%s at: %s, %d\n", g_0x0062ffe0, "C:\\EverQuest\\Suite\\Suite\\ButtonWnd.cpp", 0x6f);   // 0x005a8e00; 0x0062a790; 0x0062b478
        goto end;
    }

C16:
    {
        destY = DecalOffset.y + rect.top;
        destX = DecalOffset.x + rect.left;
        int b114 = DecalSize.cx;
        int b118 = DecalSize.cy;
        d3.left = destX;
        d3.top = destY;
        d3.right = b114 + destX;
        d3.bottom = b118 + destY;
        char t51 = IsEnabled;
        mouseOver = IsMouseOver;
        char noTint2 = (t51 == 0);
        char c16f108 = Checked;
        if (noTint2 != 0) {
            ta = ButtonTemplate.DisabledDecal;
            if (ta != 0)
                goto CA6;
            goto C98;
        } else if (c16f108 != 0) {
            if (mouseOver != 0) {
                ta = ButtonTemplate.PressedFlybyDecal;
                if (ta != 0)
                    goto CA6;
            }
            ta = ButtonTemplate.PressedDecal;
            if (ta != 0)
                goto CA6;
            goto C98;
        } else {
            if (mouseOver != 0) {
                ta = ButtonTemplate.FlybyDecal;
                if (ta != 0)
                    goto CA6;
            }
            goto C98;
        }
    }

C98:
    ta = ButtonTemplate.NormalDecal;
    if (ta == 0)
        goto FF3;

CA6:
    dr = ta->Draw(d3, clip, DecalTint, 0xff000000); // 0x00596140
    if (dr < 0) {
        TRACE_MESSAGE("%s at: %s, %d\n", g_0x0062ffe0, "C:\\EverQuest\\Suite\\Suite\\ButtonWnd.cpp", 0x7c);   // 0x005a8e00; 0x0062a790; 0x0062b478
        goto end;
    }
    goto FF3;

BORDER:
    {
        if (IsEnabled == 0)
            tint = 0xff404040;
        CRadioGroup* f104v = RadioGroup;
        if (f104v != 0 && Checked != 0) {
            rect.bottom += 2;
        }
        if (Checked != 0) {
            if (f104v != 0)
                DrawRadioBorderDown(rect, clip);   // 0x005a7400
            else
                DrawButtonBorderDown(rect, clip);   // 0x005a7400
            rect.left += 2;
            rect.right -= 2;
            rect.top += 2;
            rect.bottom -= 2;
            rect.left++;
            rect.top++;
        } else {
            if (f104v != 0)
                DrawRadioBorderUp(rect, clip);   // 0x005a7400
            else
                DrawButtonBorderUp(rect, clip);   // 0x005a7400
            rect.left += 2;
            rect.right -= 2;
            rect.top += 2;
            rect.bottom -= 2;
        }
        char b51 = (char)(IsEnabled + (int)((char*)&b51 - (char*)&b51));
        if (DrawTextures == 0)
            goto FF3;
        if (ButtonTemplate.Normal != 0) {
            dr = (ButtonTemplate.Normal)->Draw(rect, clip, tint, 0xff000000); // 0x00596140
            if (dr < 0) {
                TRACE_MESSAGE("%s at: %s, %d\n", "CTextureAnimation::Draw() failed\n", "C:\\EverQuest\\Suite\\Suite\\ButtonWnd.cpp", 0xaa);   // 0x005a8e00; 0x0062a790; 0x0062b454; 0x0062b478
                goto end;
            }
        }
        if (DrawTextures == 0)
            goto FF3;
        if (ButtonTemplate.NormalDecal == 0)
            goto FF3;
        destY = DecalOffset.y + rect.top;
        destX = DecalOffset.x + rect.left;
        int c114 = DecalSize.cx;
        int c118 = DecalSize.cy;
        d3.left = destX;
        d3.top = destY;
        d3.right = c114 + destX;
        d3.bottom = c118 + destY;
        dr = (ButtonTemplate.NormalDecal)->Draw(d3, clip, tint, 0xff000000); // 0x00596140
        if (dr < 0) {
            TRACE_MESSAGE("%s at: %s, %d\n", "CTextureAnimation::Draw() failed\n", "C:\\EverQuest\\Suite\\Suite\\ButtonWnd.cpp", 0xb6);   // 0x005a8e00; 0x0062a790; 0x0062b454; 0x0062b478
            goto end;
        }
    }

FF3:
    {
        int rep = Text.rep;
        if (rep != 0 && *(int*)(rep + 8) != 0) {
            if (Checked != 0) {
                rect.left -= 1;
                rect.right -= 1;
                rect.top += 1;
                rect.bottom += 1;
                FontPointer->DrawWrappedText(Text, *(CXRect*)&rect, *(CXRect*)&clip,   // 0x005a4a30
                    getEntityFlag() ? (int)0xffffff00 : (int)0xff808080, 0x30, 0);   // 0x00595130
            } else {
                if (IsEnabled != 0) {
                    if (IsMouseOver != 0)
                        color = (int)0xffffff00;
                    else
                        color = TextColor;
                } else {
                    color = (int)0xff808080;
                }
                FontPointer->DrawWrappedText(Text, *(CXRect*)&rect, *(CXRect*)&clip, color, 0x30, 0);   // 0x005a4a30
            }
        }
    }
    result = 0;
end:
    return result;
}
