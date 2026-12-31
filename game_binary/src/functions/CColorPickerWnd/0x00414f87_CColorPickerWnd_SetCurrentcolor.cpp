#include "CSliderWnd.h"

// 0x00414f87 CColorPickerWnd_SetCurrentcolor
// Zeal's spelling at this address (game_ui.h:799-800, SetCurrentcolor); Mac (__ZN15CColorPickerWnd15SetCurrentColorEm)
// and MMOBUGS's list (EQClasses.h:1218) have SetCurrentColor.
// Reorder channel extractions: red, green, blue



#include "CColorPickerWnd.h"
void CColorPickerWnd::SetCurrentcolor(unsigned int rgbColor)   // 0x00414f87
{
    rgbColor |= 0xff000000;

    RedValue = (rgbColor >> 16) & 0xff;
    GreenValue = (rgbColor >> 8) & 0xff;
    BlueValue = rgbColor & 0xff;

    RedSlider->SetValue(RedValue); // 0x005a6c70
    GreenSlider->SetValue(GreenValue); // 0x005a6c70
    BlueSlider->SetValue(BlueValue); // 0x005a6c70

    UpdateEditWndFromSlider(RedSlider, RedSliderInput, &RedValue); // 0x00415447
    UpdateEditWndFromSlider(GreenSlider, GreenSliderInput, &GreenValue); // 0x00415447
    UpdateEditWndFromSlider(BlueSlider, BlueSliderInput, &BlueValue); // 0x00415447

    UpdateCurrentColor(); // 0x00415032
}
