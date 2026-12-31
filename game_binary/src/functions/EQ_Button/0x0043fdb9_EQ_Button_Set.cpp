
// 0x0043fdb9 EQ_Button_Set
// Mac (__ZN9EQ_Button3SetEii) and PPC (Set__9EQ_ButtonFii) name it; ours: SetOverlayElementVisibility. It sets State
// (pressed or not; not visibility) and redraws if asked. Callers: EQ_Overlay::add_overlay_element 0x0046a359 and
// EQ_Overlay::AddButton 0x0046a401, two calls each.

#include "EQ_Button.h"
void EQ_Button::Set(int isVisible, int redrawNow)   // 0x0043fdb9
{
    State = (isVisible != 0) ? 1 : 0;
    if (redrawNow)
        draw(); // 0x0043fd44
}
