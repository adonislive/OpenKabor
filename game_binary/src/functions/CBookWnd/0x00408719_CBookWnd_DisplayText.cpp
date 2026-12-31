#include <stdio.h>  // sprintf (the real C runtime header)
#include "CBookWnd.h"
// 0x00408719 CBookWnd_DisplayText

#include "Interlocked.h"


#include "CXStr.h"

#include "CStaticTextTemplate.h"   // SetText 0x0057e440



void CBookWnd::DisplayText()   // 0x00408719
{
    int zero = 0;
    char buf[128];

    if (LeftPageNumber != (CStaticTextTemplate*)zero) {
        int p1 = CurrentPage + 1;
        sprintf(buf, (const char*)((int)"%d"), p1);  // 0x005c5f6c; 0x005fb348
        LeftPageNumber->SetText(CXStr(buf));   // 0x0057e440
    }

    if (RightPageNumber != (CStaticTextTemplate*)zero) {
        int p2 = CurrentPage + 2;
        sprintf(buf, (const char*)((int)"%d"), p2);  // 0x005c5f6c; 0x005fb348
        RightPageNumber->SetText(CXStr(buf));   // 0x0057e440
    }

    if (Page0 != (CXWnd*)zero) {
        Page0->SetWindowTextA(PageStrings[CurrentPage]);
    }

    if (Page1 != (CXWnd*)zero) {
        Page1->SetWindowTextA(PageStrings[CurrentPage + 1]);
    }
}
