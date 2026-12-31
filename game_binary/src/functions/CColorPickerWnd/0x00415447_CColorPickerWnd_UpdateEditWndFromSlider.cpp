#include "CColorPickerWnd.h"
#include "CSliderWnd.h"
#include "CEditWnd.h"

// 0x00415447 CColorPickerWnd_UpdateEditWndFromSlider
// Mac: CColorPickerWnd::UpdateEditWndFromSlider(CSliderWnd*, CEditWnd*, int*)

extern "C" int __cdecl sprintf(char*, const char*, ...);

#include "CXStr.h"



void CColorPickerWnd::UpdateEditWndFromSlider(CSliderWnd* slider, CEditWnd* editWnd, int* colorPtr)   // 0x00415447 (CSliderWnd*, CEditWnd*: Mac and MMOBUGS's list; ours was void*, void*)
{
    int value = slider->GetValue(); // 0x005a6d80
    *colorPtr = value;
    char buf[32];
    sprintf(buf, "%d", value);   // 0x005fb348
    editWnd->SetWindowTextA((const char*)buf);   // CEditWnd::SetWindowTextA 0x005a3d00
}
