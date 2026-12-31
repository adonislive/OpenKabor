#include "CEditWnd.h"

// 0x005c4250 CIMEComposition::addInputString(CXStr const&, int) (MMOBUGS EQClasses.h:2336; our earlier stand-in:
// CEditWnd_rs::ReplaceSelection(const CXStr&, bool)): replaces the edit window's selection with the string (CEditWnd::ReplaceSelection
// 0x005a3f00, the flag as a bool) and returns 0; with no window returns 1

#include "CXStr.h"
#include "CIMEComposition.h"



#pragma optimize("t", on)
int CIMEComposition::addInputString(const CXStr& s, int flag)   // 0x005c4250
{
    // Left on purpose (measured): the flag read as an int, its low byte then set to (flag != 0) in place
    // and passed as the bool; passed as flag != 0 the function is 0x40 bytes, not 0x50.
    int f = flag;
    *(bool*)&flag = (f != 0);
    if (EditWnd) {
        EditWnd->ReplaceSelection(s, *(bool*)&flag); // 0x005a3f00
        return 0;
    }
    return 1;
}
#pragma optimize("", on)
