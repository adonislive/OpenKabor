#include "Expansion.h"

// 0x10028fe0 -- makes two buttons for expansions, one above the other; an UpImage is the picture while the mouse isn't on the button. Always returns
// 1
int __cdecl createTwoExpansionButtons(UIButton **topButton, UIButton **bottomButton, const wchar_t *topImage, const wchar_t *topUpImage,
    const wchar_t *bottomImage, const wchar_t *bottomUpImage)
{
    *topButton = button_create(screenSurface, 0xc2, 0x6b, 0, topUpImage, topImage, topImage);   // 0x1005e1b0
    *bottomButton = button_create(screenSurface, 0xc2, 0x108, 0, bottomUpImage, bottomImage, bottomImage);   // 0x1005e1b0
    return 1;
}
