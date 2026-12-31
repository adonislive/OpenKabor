#include <stdio.h>  // sprintf (the real C runtime header)
#include "CIMEManager.h"
#include "CEditWnd.h"

// 0x005a2920 CEditWnd::AddItemTag (Mac; Zeal calls it): puts an item link (0x12, the tag type 0, the number, the text, 0x12) in place of the selection (ReplaceSelection 0x005a3f00); at most ten links, none while the IME composes


#include "CXStr.h"


#pragma optimize("t", on)
void CEditWnd::AddItemTag(int linkNum, char* text)   // 0x005a2920
{
    CIMEManager* pIme = g_pImeManager;   // 0x00809dc0
    if (pIme) {
        if (pIme->getInputState() == 1) // 0x005a8d20
            return;
    }
    if (item_link_count >= 10)
        return;

    CXStr localStr;
    char buffer[256];
    sprintf(buffer, "%c%d%06d%s%c", 0x12, 0, linkNum, text, 0x12);  // 0x005c5f6c; 0x0062b56c
    localStr = (const char*)buffer;
    ReplaceSelection(localStr, 0); // 0x005a3f00
}
#pragma optimize("", on)
