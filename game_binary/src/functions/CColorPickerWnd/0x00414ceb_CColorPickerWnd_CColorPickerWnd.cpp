#include "CEditWnd.h"
#include "CColorPickerWnd.h"
#include "CButtonWnd.h"
namespace UdpLibrary {   // definer's declaration (?ProcessIcmpErrors@UdpManager@UdpLibrary@@QAEXXZ, 0x0043777e: the folded empty member)
class UdpManager { public: void ProcessIcmpErrors(); };
}
#include <stdio.h>  // sprintf (the real C runtime header)
#include "CEditBaseWnd.h"
#include "CSliderWnd.h"
// 0x00414ceb CColorPickerWnd_CColorPickerWnd
// Remove virtual ~CColorPickerWnd() — see if vtable still emitted and stack shrinks



#include "CXStr.h"

#include "CSidlScreenWnd.h"

#include "CXWnd.h"
#include "CControlTemplate.h"



// 0x00414ceb CColorPickerWnd::CColorPickerWnd
CColorPickerWnd::CColorPickerWnd(int* parent)
    : CSidlScreenWnd((CXWnd*)parent, CXStr("ColorPickerWnd"), 0xfffffeff, 0)   // 0x005fc784
{
    int zero = 0;
    if (SidlPiece) {
        WindowStyleFlags |= ((CControlTemplate*)SidlPiece)->Style | 0x800;
        Activated = (char)zero;
        CallerWnd = (CXWnd*)zero;
        RedValue = zero;
        GreenValue = zero;
        BlueValue = zero;
        MaxValue = 0xff;
        CreateChildren();

        char buf[64];
        for (int i = 0; i < 16; i++) {
            sprintf(buf, "CPW_TC%dButton", i);  // 0x005c5f6c; 0x005fc774
            CButtonWnd* item = (CButtonWnd*)GetChildItem(CXStr(buf));
            TCButton[i] = item;
            item->DecalTint = item->TextColor;
        }

        RedSlider = (CSliderWnd*)GetChildItem(CXStr("CPW_RedSlider"));   // 0x005fc764
        RedSliderInput = (CEditWnd*)GetChildItem(CXStr("CPW_RedSliderInput"));   // 0x005fc750
        GreenSlider = (CSliderWnd*)GetChildItem(CXStr("CPW_GreenSlider"));   // 0x005fc740
        GreenSliderInput = (CEditWnd*)GetChildItem(CXStr("CPW_GreenSliderInput"));   // 0x005fc728
        BlueSlider = (CSliderWnd*)GetChildItem(CXStr("CPW_BlueSlider"));   // 0x005fc718
        BlueSliderInput = (CEditWnd*)GetChildItem(CXStr("CPW_BlueSliderInput"));   // 0x005fc704

        ((CSliderWnd*)(((CSliderWnd*)(int)RedSlider)))->SetNumTicks(0x100); // 0x005a6cc0
        ((CSliderWnd*)(((CSliderWnd*)(int)GreenSlider)))->SetNumTicks(0x100); // 0x005a6cc0
        ((CSliderWnd*)(((CSliderWnd*)(int)BlueSlider)))->SetNumTicks(0x100); // 0x005a6cc0

        AcceptButton = (CButtonWnd*)GetChildItem(CXStr("CPW_Accept_Button"));   // 0x005fc6f0

        if ((int)RedSliderInput) {
            RedSliderInput->FilterMode = 3;
            ((CEditBaseWnd*)(((CEditBaseWnd*)(int)RedSliderInput)))->SetMaxChars(3); // 0x0040401c
        }
        if ((int)GreenSliderInput) {
            GreenSliderInput->FilterMode = 3;
            ((CEditBaseWnd*)(((CEditBaseWnd*)(int)GreenSliderInput)))->SetMaxChars(3); // 0x0040401c
        }
        if ((int)BlueSliderInput) {
            BlueSliderInput->FilterMode = 3;
            ((CEditBaseWnd*)(((CEditBaseWnd*)(int)BlueSliderInput)))->SetMaxChars(3); // 0x0040401c
        }

        SetZLayer(0xc7); // 0x00575690
        ((UdpLibrary::UdpManager*)this)->ProcessIcmpErrors();   /* 0x0043777e */
    }
}
