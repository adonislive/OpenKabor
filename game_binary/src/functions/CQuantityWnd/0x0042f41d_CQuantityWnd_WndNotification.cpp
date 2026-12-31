#include "CQuantityWnd.h"

// 0x0042f41d CQuantityWnd::WndNotification
#pragma optimize("s", on)



#include "CSidlScreenWnd.h"
int CQuantityWnd::WndNotification(CXWnd* sender, unsigned int msg, void* data)   // 0x0042f41d
{
    if ((*(unsigned int*)&msg) == 0xd) {
        if (((void*)sender) == (void*)Slider) {
            UpdateEditWndFromSlider(); // 0x0042f54f
            return 0;
        }
        if (((void*)sender) == (void*)SliderInput) {
            CheckMaxEditWnd(); // 0x0042f48c
        }
    }
    else if ((*(unsigned int*)&msg) == 6) {
        if (((void*)sender) == (void*)SliderInput) {
            UpdateSliderFromEditWnd(); // 0x0042f5d0
            Accept(); // 0x0042f65a
            return 0;
        }
    }
    else if ((*(unsigned int*)&msg) == 1) {
        if (((void*)sender) == (void*)AcceptButton) {
            UpdateSliderFromEditWnd(); // 0x0042f5d0
            Accept(); // 0x0042f65a
            return 0;
        }
    }
    return ((CSidlScreenWnd*)(this))->CSidlScreenWnd::WndNotification((CXWnd*)(((void*)sender)), (*(unsigned int*)&msg), data); // 0x0056e920
}
