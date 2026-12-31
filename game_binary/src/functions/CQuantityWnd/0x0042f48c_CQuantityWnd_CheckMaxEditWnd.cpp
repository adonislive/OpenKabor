#include <stdlib.h>  // _itoa, atoi (the real C runtime header)
#include "CQuantityWnd.h"
#include "CEditWnd.h"
#include "CSliderWnd.h"
// 0x0042f48c CQuantityWnd_CheckMaxEditWnd


#include "CXStr.h"

#define VF virtual void
#undef VF



#pragma optimize("s", on)
void CQuantityWnd::CheckMaxEditWnd()   // 0x0042f48c
{
    CXStr localStr;
    localStr = SliderInput->GetWindowTextA();
    int v = atoi((char*)localStr);  // 0x005c67f6
    int max = MaxQuantity;
    if (v > max) {
        Slider->SetValue(max); // 0x005a6c70
        SliderInput->SetWindowTextA(_itoa(max, (char*)localStr, 10));  // 0x005d65ab
    }
}
#pragma optimize("", on)
