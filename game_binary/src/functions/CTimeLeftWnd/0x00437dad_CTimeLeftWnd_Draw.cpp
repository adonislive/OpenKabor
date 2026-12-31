#include "CXStr.h"
#include "CXWnd.h"

// 0x00437dad CTimeLeftWnd_Draw
// Apply f131 pattern: inline copy ctor + dtor body
#include "CTimeLeftWnd.h"


#include "CTextureFont.h"


// 0x00437dad
int CTimeLeftWnd::Draw()   // 0x00437dad, vtable slot 3
{
    CXRect rect1 = GetScreenClipRect(); // 0x00574d30
    int xPos = rect1.right - FontPointer->GetTextExtent(TimeStr);   // 0x005a48b0

    return FontPointer->DrawWrappedText(TimeStr, xPos, 0, rect1.Width(), GetClientClipRect(), Color, 0, 0); // 0x005a4970; 0x004187e6; 0x00574c10
}
