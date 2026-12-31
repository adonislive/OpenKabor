#include "CEditWnd.h"

// 0x005a3df0 CEditWnd::GetWindowTextA (Mac, MMOBUGS; our earlier name: GetAndIncrementRefCount): a copy of InputText
#pragma optimize("y", off)
#pragma optimize("t", on)
CXStr CEditWnd::GetWindowTextA() const   // 0x005a3df0
{
    return InputText;
}
#pragma optimize("", on)
