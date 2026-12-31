#include "CXWnd.h"
#include "CSocialEditWnd.h"

// 0x00433044 CSocialEditWnd_ClickedClear
// Mac (__ZN14CSocialEditWnd12ClickedClearEv) and MMOBUGS's list (EQClasses.h:4106, EQClasses.cpp:2612); not found in
// PPC's strings. Ours: ClearSocialEditFields. It empties the name box and the five line boxes.
// Caller: WndNotification 0x00432e9d, when ClearButton is clicked.

extern "C" const char g_0x0062ffe0[];  // EmptyStringValue

#include "CXStr.h"

#define VF virtual void
#undef VF


#pragma optimize("y", off)
void CSocialEditWnd::ClickedClear()   // 0x00433044
{
    if ((CXWnd*)NameInput)
        ((CXWnd*)NameInput)->SetWindowTextA(g_0x0062ffe0);

    for (int i = 0; i < 5; i++) {
        if ((CXWnd*)LineInput[i])
            ((CXWnd*)LineInput[i])->SetWindowTextA(g_0x0062ffe0);
    }
}
#pragma optimize("", on)
