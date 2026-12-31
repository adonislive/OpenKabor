// CXMLSOMElementType::GetItemIdx (0x005910e0) -- the index of the named item
// #pragma optimize("ty", on), as CSidlScreenWnd::GetSidlPiece 0x0056efb0 has it


#include "CXMLSOMElementType.h"
#pragma optimize("t", on)

int CXMLSOMElementType::GetItemIdx(CXStr searchKey)   // 0x005910e0
{
    for (int index = 0; index < Items.Count; index++) {
        if (Items.Pages[index >> Items.PageShift][index & Items.PageMask] == searchKey)   // 0x00576a70
            return index;
    }
    return -1;
}
#pragma optimize("", on)
