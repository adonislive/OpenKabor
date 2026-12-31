#include "CEditWnd.h"
#include <stdlib.h>  // _itoa, atoi (the real C runtime header)
#include "CSliderWnd.h"
#include "CColorPickerWnd.h"
// 0x0041506c CColorPickerWnd_CheckMaxEditWnd
// MMOBUGS's list's name only (EQClasses.h:1217, void CheckMaxEditWnd(void)); ours: UpdateSlidersFromEditBoxes. For each
// of the three edit boxes it reads the value, clamps it to MaxValue (writing the clamped value back to the box) and
// sets the slider: the clamp of CQuantityWnd::CheckMaxEditWnd 0x0042f48c, for red, green and blue. Caller:
// WndNotification 0x00415241 (message 13 from one of the edit boxes).
// 0x0041506c — single 'v' variable, reassigned to MaxValue inside if


#include "CXStr.h"


void CColorPickerWnd::CheckMaxEditWnd()   // 0x0041506c
{
    CXStr colorStr;
    int v;

    // ----- Red -----
    colorStr = RedSliderInput->GetWindowTextA();
    v = atoi((char*)colorStr);  // 0x005c67f6
    if (v > MaxValue) {
        v = MaxValue;
        RedSliderInput->SetWindowTextA(_itoa(v, (char*)colorStr, 10));  // 0x005d65ab
    }
    RedSlider->SetValue(v); // 0x005a6c70

    // ----- Green -----
    colorStr = GreenSliderInput->GetWindowTextA();
    v = atoi((char*)colorStr);  // 0x005c67f6
    if (v > MaxValue) {
        v = MaxValue;
        GreenSliderInput->SetWindowTextA(_itoa(v, (char*)colorStr, 10));  // 0x005d65ab
    }
    GreenSlider->SetValue(v); // 0x005a6c70

    // ----- Blue -----
    colorStr = BlueSliderInput->GetWindowTextA();
    v = atoi((char*)colorStr);  // 0x005c67f6
    if (v > MaxValue) {
        v = MaxValue;
        BlueSliderInput->SetWindowTextA(_itoa(v, (char*)colorStr, 10));  // 0x005d65ab
    }
    BlueSlider->SetValue(v); // 0x005a6c70
}
