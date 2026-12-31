#include "CEditWnd.h"
#include <stdlib.h>  // atoi (the real C runtime header)
#include "CColorPickerWnd.h"
#include "CSliderWnd.h"

// 0x00415488 CColorPickerWnd_UpdateSliderFromEditWnd
// Mac's and MMOBUGS's list's name (__ZN15CColorPickerWnd23UpdateSliderFromEditWndEP10CSliderWndP8CEditWndPi,
// EQClasses.h:1222); ours: UpdateSliderFromEditBox. It reads the edit box, stores the value and sets the slider, the
// reverse of UpdateEditWndFromSlider 0x00415447. Caller: WndNotification 0x00415241.
// __stdcall, 3 stack params, SEH prolog
// Gets text from editWnd via virtual call, atoi, SetValue on slider


#include "CXStr.h"



void CColorPickerWnd::UpdateSliderFromEditWnd(CSliderWnd* slider, CEditWnd* editWnd, int* out)   // 0x00415488 (CSliderWnd*, CEditWnd*: Mac and MMOBUGS's list; ours was void*, void*)
{
    CXStr localStr;
    localStr = editWnd->GetWindowTextA();   // CEditWnd::GetWindowTextA 0x005a3df0
    int value = atoi((const char*)localStr);  // 0x005c67f6
    *out = value;
    slider->SetValue(value); // 0x005a6c70
}
