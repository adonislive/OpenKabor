#include "CEditWnd.h"
// 0x005a3d00 CEditWnd::SetWindowTextA (Mac, MMOBUGS; our earlier name: SetText)
#include "CIMEManager.h"   // g_pImeManager

#include "CXStr.h"


#pragma optimize("t", on)
// 0x005a3d00 (the real virtual, so the vtable slot reaches it)
void CEditWnd::SetWindowTextA(CXStr text)   // 0x005a3d00
{
    if (g_pImeManager)   // 0x00809dc0
        text.SetEncoding(1);

    int maxLen = MaxChars;
    if (maxLen > 0) {
        int textLen = text.rep ? *(int*)(text.rep + 8) : 0;
        if (textLen > maxLen) {
            text = text.Left(maxLen);
        }
    }

    InputText = text;
    ProcessText(); // 0x005a2a00

    int derivedLen = Text.rep ? *(int*)(Text.rep + 8) : 0;
    Caret_End = derivedLen;
    Caret_Start = derivedLen;
}
#pragma optimize("", on)
