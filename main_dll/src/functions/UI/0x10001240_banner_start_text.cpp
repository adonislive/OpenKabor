#include <wchar.h>
#include "UI.h"
#include "TextStyles.h"

// 0x10001240 -- starts the banner's text at the banner's right end. It is always the first text; the others are never shown
void __cdecl banner_start_text()
{
    HDC dc;

    bannerImage->surface->GetDC(&dc);   // 0x1005e024
    font_select(dc, TEXTSIZE_BOLD, FW_SEMIBOLD);
    GetTextExtentPoint32W(dc, bannerLines[0], wcslen(bannerLines[0]), &bannerSize);   // 0x1005df10, 0x1005e018
    bannerImage->surface->ReleaseDC(dc);   // 0x1005e024
    bannerRunning = true;   // 0x1005e038
    bannerText = bannerLines[0];   // 0x1005e020, 0x1005df10
    bannerX = 0x198;   // 0x1005e014
    bannerWidthShown = 0;   // 0x1005e010
}
