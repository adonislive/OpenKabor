// CXMLDataClass::GetNumLeaf (0x005a93b0) -- the number of its items that are set (IsLeaf)
// (MMOBUGS EQClasses.h:4763 int GetNumLeaf())
// Source shape: the array's fields are read in place on each pass, not kept in locals
#pragma optimize("t", on)
#include "CXMLDataClass.h"

int CXMLDataClass::GetNumLeaf()   // 0x005a93b0
{
    int result = 0;
    int i = 0;
    if (Items.Count > 0) {
        do {
            if (Items.Pages[i >> Items.PageShift][Items.PageMask & i].IsLeaf != 0)
                result++;
            i++;
        } while (i < Items.Count);
    }
    return result;
}
