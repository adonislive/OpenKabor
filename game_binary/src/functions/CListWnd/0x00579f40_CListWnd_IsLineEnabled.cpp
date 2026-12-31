#include "CListWnd.h"
#include "SListWndLine.h"   // the element
#pragma optimize("t", on)





// 0x00579f40 CListWnd::IsLineEnabled (MMOBUGS IsLineEnabled(int) const): the line's Enabled, 0 out of range
// Left on purpose (measured): MMOBUGS returns bool; so declared, the build reads 0 of 4: the functions after this one
// (EnableLine 0x00579f90 on) move 0x10 later. The line keeps Enabled as an unsigned char (SListWndLine.h), so it returns the char.
char CListWnd::IsLineEnabled(int index) const   // 0x00579f40
{
    if (index < 0 || index >= Lines.count) {
        return 0;
    }
    return Lines[index].Enabled;
}
