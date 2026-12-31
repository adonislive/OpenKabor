#include "CEditWnd.h"

// 0x005a41b0 CEditWnd::ReplaceSelection, the one-character form (Mac, MMOBUGS ReplaceSelection(char, bool); our earlier name: AddItemTag):
// the character as a string in place of the selection (ReplaceSelection 0x005a3f00)

#include "CXStr.h"


#pragma optimize("t", on)
void CEditWnd::ReplaceSelection(char charArg, bool selectionMode)   // 0x005a41b0
{
    CXStr strLocal((char)charArg);
    ReplaceSelection(strLocal, selectionMode); // 0x005a3f00
}
#pragma optimize("", on)
