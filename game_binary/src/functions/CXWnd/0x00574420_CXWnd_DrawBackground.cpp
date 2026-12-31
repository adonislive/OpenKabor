#include "CXWndDrawTemplate.h"
// 0x00574420 CXWnd::DrawBackground -- Mac DrawBackground() const, vtable slot 8: unless style 0x400, fills the
// client clip rect with the colour at +0x6c through the draw template's background texture (DrawTemplate +4,
// CUITextureInfo::Tile 0x005a91e0). Was the stand-in CXWnd_DCB::DrawClientBackground.

#include "CXWnd.h"
#include "CUITextureInfo.h"
extern "C" char strings_DrawChildrenFailed[];   // 0x0062a8c4

void __cdecl TRACE_MESSAGE(const char*, ...);   // 0x005a8e00

#pragma optimize("t", on)
int CXWnd::DrawBackground() const   // 0x00574420
{
    int result = -1;
    if ((WindowStyleFlags & 0x400) == 0) {
        CXRect clip = GetClientClipRect();   // 0x00574c10
        unsigned long colors[4];
        colors[0] = 0xff000000;
        colors[1] = 0xff000000;
        colors[2] = 0xff000000;
        colors[3] = 0xff000000;
        unsigned long bg[4];
        bg[0] = BGTint;
        bg[1] = BGTint;
        bg[2] = BGTint;
        bg[3] = BGTint;
        if (((const CUITextureInfo*)(&DrawTemplate->Background))->Tile(clip, bg, colors) < 0) { // 0x005a91e0
            TRACE_MESSAGE(strings_DrawChildrenFailed + 104);   // 0x005a8e00; 0x0062a92c
            goto done;
        }
    }
    result = 0;
done:
    return result;
}
#pragma optimize("s", on)
