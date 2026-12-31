#include "CTextureAnimation.h"
#include "CXWnd.h"
#include "CSliderWnd.h"

// 0x005a7150 CSliderWnd::DrawThumb (Mac, MMOBUGS EQClasses.h:4083 int DrawThumb() const; our earlier name: DrawSliderBackground): draws the thumb in its
// rect (GetThumbRect 0x005a6f00): disabled, pressed (pressed-flyby while the mouse is on it), flyby or normal, the normal one when the
// chosen one is missing (CTextureAnimation::Draw 0x00596140, GetClientClipRect 0x00574c10)
#pragma optimize("t", on)




int CSliderWnd::DrawThumb() const   // 0x005a7150
{
    CXRect clipRect;
    CTextureAnimation* anim;
    CTextureAnimation* tmp;

    CXRect sliderRect = GetThumbRect(); // 0x005a6f00

    char held = IsEnabled;
    char f14d = Clicked;

    if (held == 0) {
        anim = Thumb.Disabled;
        if (anim != 0) goto draw;
        goto def;
    }
    if (Held != 0) {
        if (f14d != 0) {
            tmp = Thumb.PressedFlyby;
            if (tmp != 0) { anim = tmp; goto draw; }
        }
        anim = Thumb.Pressed;
        if (anim != 0) goto draw;
        goto def;
    }
    if (f14d == 0) goto def;
    anim = Thumb.Flyby;
    if (anim != 0) goto draw;

def:
    anim = Thumb.Normal;

draw:
    return anim->Draw(sliderRect, GetClientClipRect(), -1, 0xFF000000); // 0x00574c10 ; 0x00596140
}
#pragma optimize("", on)
