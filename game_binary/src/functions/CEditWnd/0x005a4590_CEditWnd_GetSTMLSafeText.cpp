#include "CXStr.h"
// 0x005a4590 CEditWnd::GetSTMLSafeText (Mac, MMOBUGS; our earlier name: GetEscapedText): the window's text (GetWindowTextA, slot 69, 0x005a3df0) made safe for STML: & becomes &AMP; (unless one already starts there), < becomes &LT;
#include "Interlocked.h"


#include "CEditWnd.h"

#pragma optimize("y", off)
#pragma optimize("t", on)
CXStr CEditWnd::GetSTMLSafeText()   // 0x005a4590
{
    CXStr textContent;
    textContent = GetWindowTextA();   // slot 69; 0x00576140
    textContent.SetEncoding(1); // 0x00577e50

    int currentPos = 0;
    while (true) {
        int len = textContent.rep ? *(int*)((char*)textContent.rep + 8) : 0;
        if (currentPos >= len) break;
        short charCode = textContent.GetUnicode(currentPos); // 0x005762c0
        if (charCode == 0x26) {
            char different;
            {
                CXStr ampReplacement("AMP;");   // 0x005fc684
                different = textContent.Mid(currentPos + 1, 4).Compare(ampReplacement, 0) != 0; // 0x004136d5
            }
            if (different) {
                CXStr ampStr("AMP;");   // 0x005fc684
                textContent.Insert(currentPos + 1, ampStr); // 0x005776d0
            }
        } else if (charCode == 0x3c) {
            textContent.SetChar(currentPos, 0x26); // 0x00576250
            CXStr ltStr("LT;");   // 0x005fc678
            textContent.Insert(currentPos + 1, ltStr); // 0x005776d0
        }
        currentPos++;
    }
    return textContent;
}
#pragma optimize("", on)
