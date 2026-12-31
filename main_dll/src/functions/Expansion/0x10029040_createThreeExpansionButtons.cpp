#include "Expansion.h"

// 0x10029040 -- makes three buttons for expansions, one above and two below. Always returns 1
int __cdecl createThreeExpansionButtons(UIButton **topButton, UIButton **leftButton, UIButton **rightButton, const wchar_t *topImage, const wchar_t *topUpImage,
    const wchar_t *leftImage, const wchar_t *leftUpImage, const wchar_t *rightImage, const wchar_t *rightUpImage)
{
    *topButton = button_create(screenSurface, 0xc2, 0x6b, 0, topUpImage, topImage, topImage);   // 0x1005e1b0
    *leftButton = button_create(screenSurface, 0x41, 0x108, 0, leftUpImage, leftImage, leftImage);   // 0x1005e1b0
    *rightButton = button_create(screenSurface, 0x143, 0x108, 0, rightUpImage, rightImage, rightImage);   // 0x1005e1b0
    return 1;
}
