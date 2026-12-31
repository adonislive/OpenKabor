#include "CParamControl.h"

// 0x005bb610 CParamListbox::GetStreamSize (Mac, MMOBUGS EQClasses.h:3269): the CParamControl part's size
// (CParamControl::GetStreamSize 0x005baba0) + 4 (the column count) + each column's (CParamListboxColumn::GetStreamSize 0x005bafe0)
// + 1 (OwnerDraw)


#pragma optimize("t", on)



#include "CParamListbox.h"
int CParamListbox::GetStreamSize()   // 0x005bb610
{
    int total = CParamControl::GetStreamSize() + 4; // 0x005baba0
    int i = 0;
    if (Columns.Count > 0) {
        do {
            CParamListboxColumn* obj = &Columns.Pages[i >> Columns.PageShift][i & Columns.PageMask];
            total += obj->GetStreamSize();
            i++;
        } while (i < Columns.Count);
    }
    return total + 1;
}
