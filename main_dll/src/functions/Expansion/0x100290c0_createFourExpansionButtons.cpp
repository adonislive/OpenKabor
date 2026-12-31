#include "Expansion.h"

// 0x100290c0 -- makes four buttons for expansions, two above and two below. Always returns 1
int __cdecl createFourExpansionButtons(UIButton **topLeftButton, UIButton **topRightButton, UIButton **bottomLeftButton, UIButton **bottomRightButton,
    const wchar_t *topLeftImage, const wchar_t *topLeftUpImage, const wchar_t *topRightImage, const wchar_t *topRightUpImage,
    const wchar_t *bottomLeftImage, const wchar_t *bottomLeftUpImage, const wchar_t *bottomRightImage, const wchar_t *bottomRightUpImage)
{
    *topLeftButton = button_create(screenSurface, 0x41, 0x6b, 0, topLeftUpImage, topLeftImage, topLeftImage);   // 0x1005e1b0
    *topRightButton = button_create(screenSurface, 0x143, 0x6b, 0, topRightUpImage, topRightImage, topRightImage);   // 0x1005e1b0
    *bottomLeftButton = button_create(screenSurface, 0x41, 0x108, 0, bottomLeftUpImage, bottomLeftImage, bottomLeftImage);   // 0x1005e1b0
    *bottomRightButton = button_create(screenSurface, 0x143, 0x108, 0, bottomRightUpImage, bottomRightImage, bottomRightImage);   // 0x1005e1b0
    return 1;
}
