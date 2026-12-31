#include "UI.h"

// 0x100014f0 -- makes a button with one of the ready-made sets of pictures, standardButtons[button]
UIButton * __cdecl button_create_standard(UISurface *parent, int x, int y, int flags, int button)
{
    return button_create(parent, x, y, flags, standardButtons[button].normalImage,
                         standardButtons[button].pressedImage, standardButtons[button].hotImage);   // 0x100550e8
}
