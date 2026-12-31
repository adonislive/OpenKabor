#include <string.h>
#include <wchar.h>
#include "UI.h"
#include "TextStyles.h"

// 0x10001300 -- moves the banner's text one pixel to the left and draws it; the screens with a banner call it in every round of their loop. A
// character that has reached the left end is dropped, and after the last one the text starts again
void __cdecl banner_update()
{
    HDC dc;
    RECT area;
    SIZE size;
    char text[0x100];

    if (bannerRunning) {   // 0x1005e038
        surface_blit(screenSurface, 0x16, 0x14, bannerTextBackground, 0, 0, 0x182, 0x13, 0);   // 0x1005e1b0, 0x1005e02c
        if (*bannerText == 0)   // 0x1005e020
            banner_start_text();
        area.left = bannerX;   // 0x1005e014
        area.right = bannerX + bannerWidthShown;   // 0x1005e014, 0x1005e010
        if (area.right > 0x198)
            area.right = 0x198;
        area.top = 0x14;
        area.bottom = bannerSize.cy + 0x14;   // 0x1005e018
        screenSurface->surface->GetDC(&dc);   // 0x1005e1b0
        SetTextColor(dc, TEXTCOLOR_BLUE);
        SetBkMode(dc, TRANSPARENT);
        font_select(dc, TEXTSIZE_BOLD, FW_SEMIBOLD);
        convertWideStringToBytes(bannerText, text, 0x100);   // 0x1005e020
        DrawTextA(dc, text, strlen(text), &area, DT_SINGLELINE);
        bannerX--;   // 0x1005e014
        if (bannerWidthShown < bannerSize.cx)   // 0x1005e010, 0x1005e018
            bannerWidthShown++;   // 0x1005e010
        if (bannerX < 0x16) {   // 0x1005e014
            GetTextExtentPoint32W(dc, bannerText, 1, &size);   // 0x1005e020
            if (0x17 - bannerX >= size.cx) {   // 0x1005e014
                bannerX = 0x16;   // 0x1005e014
                bannerText++;   // 0x1005e020
                if (*bannerText == 0)   // 0x1005e020
                    banner_start_text();
                else
                    GetTextExtentPoint32W(dc, bannerText, wcslen(bannerText), &bannerSize);   // 0x1005e020, 0x1005e018
            }
        }
        screenSurface->surface->ReleaseDC(dc);   // 0x1005e1b0
        surface_blit(screenSurface, 0, 0, bannerImage, 0, 0, 0x16, 0x31, 0);   // 0x1005e1b0, 0x1005e024
    }
}
