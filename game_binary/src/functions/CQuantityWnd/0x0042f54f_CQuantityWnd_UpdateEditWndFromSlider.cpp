#include "CBazaarWnd.h"
#include <stdio.h>  // sprintf (the real C runtime header)
#include "CQuantityWnd.h"
#include "CSliderWnd.h"
#include "CEditWnd.h"
// 0x0042f54f CQuantityWnd_UpdateEditWndFromSlider



#include "CXStr.h"



#pragma optimize("s", on)
void CQuantityWnd::UpdateEditWndFromSlider()   // 0x0042f54f
{
    char buf[0x100];
    if ((int)CallerWnd == (int)g_pBazaarWnd && Slider->GetValue() == 0) { // 0x005a6d80
        sprintf(buf, " ");  // 0x005c5f6c; 0x005fbefc
    } else {
        int val = Slider->GetValue(); // 0x005a6d80
        sprintf(buf, "%d", val);  // 0x005c5f6c; 0x005fb348
    }

    SliderInput->SetWindowTextA(buf);   // slot 59 (buf -> CXStr)
}
#pragma optimize("", on)
