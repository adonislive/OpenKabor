extern "C" int g_0x0079541c;

#include "EQ_Button.h"

#include "EQ_Image.h"   // EQ_Image::draw(tagRECT*, int) 0x0044fc9b (was a local struct EQ_Image with draw(CXRect_ov&, int))

// 0x0043fd44 EQ_Button_draw
// Mac (__ZN9EQ_Button4drawEv) and PPC (draw__9EQ_ButtonFv) name it, lower case as the old UI's draws are; ours:
// drawButtonImage, labelled OvElement_v::DrawButton. It draws DownImage while State is set, else UpImage. Callers:
// EQ_Overlay::draw 0x0046a0cc, and this class's 0x0043fd75 and 0x0043fdb9.
void EQ_Button::draw()   // 0x0043fd44
{
    short imageIdx;
    if (State != 0) {
        imageIdx = DownImage;
    } else {
        imageIdx = UpImage;
    }
    if (imageIdx < 0)
        return;
    EQ_Image* img = (EQ_Image*)((int*)&g_0x0079541c)[imageIdx];
    if (!img)
        return;
    img->draw((tagRECT*)Rect, 1);   // 0x0044fc9b
}
