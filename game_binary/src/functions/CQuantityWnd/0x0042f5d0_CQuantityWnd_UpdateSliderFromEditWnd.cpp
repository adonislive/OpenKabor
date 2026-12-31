#include <stdlib.h>  // atoi (the real C runtime header)
#include "CQuantityWnd.h"
#include "CEditWnd.h"
#include "CSliderWnd.h"

// 0x0042f5d0 CQuantityWnd_UpdateSliderFromEditWnd

#include "CXStr.h"

#define VF virtual void
#undef VF



#pragma optimize("s", on)
void CQuantityWnd::UpdateSliderFromEditWnd()   // 0x0042f5d0
{
    CXStr localStr;
    localStr = SliderInput->GetWindowTextA();
    Slider->SetValue(atoi((const char*)localStr));  // 0x005c67f6; 0x005a6c70
}
#pragma optimize("", on)
