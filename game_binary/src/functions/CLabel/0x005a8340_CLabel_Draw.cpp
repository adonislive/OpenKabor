#include "CLabel.h"
#include "CXWnd.h"
// 0x005a8340 CLabel::Draw (Mac, MMOBUGS)
#include "Interlocked.h"

#pragma optimize("t", on)
#pragma optimize("y", off)

#include "CXStr.h"

extern "C" void __cdecl GetLabelFromEQ(int labelId, CXStr* outText, char* outFlag, int* outColor);   // 0x00436680



#include "CTextureFont.h"
// 0x005a8340
int CLabel::Draw()   // CLabel vtable 0x005eb870 slot 3 (0x005a8340)
{
    CXStr labelText;
    if (EQType <= 0)
        goto doDraw;
    {
        char b11;
        int color;
        GetLabelFromEQ(EQType, &labelText, &b11, &color);   // 0x00436680
        int f68;
        char changed = GetWindowTextA().Compare(*(CXStr*)&labelText, 0) != 0 || (f68 = TextColor) != color;
        if (changed) {
            SetWindowTextA(labelText);
            if (b11)
                TextColor = color;
        }
    }

doDraw:
    CXRect textRect = GetClientRect();
    CXRect clipRect = GetClientClipRect(); // 0x00574c10

    int flags = NoWrap ? 1 : 0;
    if (AlignCenter == 0)
        flags |= AlignRight ? 8 : 0;
    flags |= AlignCenter ? 0x10 : 0;

    return FontPointer->DrawWrappedText(CXStr(Text), *(CXRect*)&textRect, *(CXRect*)&clipRect, TextColor, flags, 0);   // 0x005a4a30
}
#pragma optimize("", on)
