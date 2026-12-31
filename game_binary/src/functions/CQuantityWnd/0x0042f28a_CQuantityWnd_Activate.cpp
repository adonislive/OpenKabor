#include "CQuantityWnd.h"
#include "CSliderWnd.h"
// 0x0042f28a CQuantityWnd_Activate

#include "CXWndManager.h"
extern "C" CXWndManager** g_ppCXWndManager;   // 0x00809c34; CXWnd::sm_pMgr: the address of the window manager pointer






#include "CXWnd.h"
#include "CXPoint.h"
void CQuantityWnd::Activate(CXWnd* callerWnd, int maxQuantity, int quantity, int x, int y, bool shiftTakesAll)   // 0x0042f28a
{
    struct { int left, top, right, bottom; } rect;   // eqgame zeroes only its right / bottom
    rect.right = 0;
    rect.bottom = 0;

    CallerWnd = callerWnd;
    MaxQuantity = maxQuantity;

    if (maxQuantity == 0) {
        Deactivate();   // slot 34
        return;
    }

    Quantity = 0;
    if (maxQuantity < 2) {
        Quantity = maxQuantity;
    }

    if (shiftTakesAll) {
        if (g_pCXWndManager->GetKeyboardFlags() & 1) {   // 0x00809db4
            Quantity = maxQuantity;
        } else {
            unsigned int kf = g_pCXWndManager->GetKeyboardFlags();   // 0x00809db4
            if (((unsigned char)(kf >> 1)) & 1) {
                Quantity = 1;
            }
        }
    }

    Slider->SetNumTicks(maxQuantity + 1); // 0x005a6cc0
    Slider->SetValue(Quantity); // 0x005a6c70

    if (Quantity != 0) {
        Accept(); // 0x0042f65a
        return;
    }

    Slider->SetValue(quantity); // 0x005a6c70
    UpdateEditWndFromSlider(); // 0x0042f54f

    if (x > -1 && y > -1) {
        CXRect* p = (CXRect*)((this->*(CXRect* (CXWnd::*)(CXRect*) const)&CXWnd::GetRelativeRect)((CXRect*)(&rect))); // 0x005750c0; cast kept on purpose (measured): without it there are more arguments than the declaration takes (C2197)
        int width = p->right - p->left;
        if (width + x > (*g_ppCXWndManager)->ScreenWidth) {   // 0x00809c34
            int saved;
            saved = (*g_ppCXWndManager)->ScreenWidth + (int)((char*)&saved - (char*)&saved);   // 0x00809c34
            p = (CXRect*)((this->*(CXRect* (CXWnd::*)(CXRect*) const)&CXWnd::GetRelativeRect)((CXRect*)(&rect))); // 0x005750c0; cast kept on purpose (measured): without it there are more arguments than the declaration takes (C2197)
            x = (p->left - p->right) + saved;
        }
        p = (CXRect*)((this->*(CXRect* (CXWnd::*)(CXRect*) const)&CXWnd::GetRelativeRect)((CXRect*)(&rect))); // 0x005750c0; cast kept on purpose (measured): without it there are more arguments than the declaration takes (C2197)
        int height = p->bottom - p->top;
        if (height + y > (*g_ppCXWndManager)->ScreenHeight) {   // 0x00809c34
            int saved;
            saved = (*g_ppCXWndManager)->ScreenHeight + (int)((char*)&saved - (char*)&saved);   // 0x00809c34
            p = (CXRect*)((this->*(CXRect* (CXWnd::*)(CXRect*) const)&CXWnd::GetRelativeRect)((CXRect*)(&rect))); // 0x005750c0; cast kept on purpose (measured): without it there are more arguments than the declaration takes (C2197)
            y = (p->top - p->bottom) + saved;
        }
        Move(CXPoint(x, y)); // 0x00573560
    } else {
        Center(); // 0x00574a80
    }

    ((CXWnd*)SliderInput)->SetFocus(); // 0x00572290
    Show(1, 1); // 0x00572310
    Activated = 1;
}
