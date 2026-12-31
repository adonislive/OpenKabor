// CXMLSOMSchema::GetElementTypeIdx (0x005911a0)
// The shape of CXMLSOMElementType::GetItemIdx 0x005910e0 (the by-value CXStr, the search loop, inline SEH); here the
// entries are 0x70 bytes and the fields +0x20..+0x2c. The by-value CXStr's destructor runs inline at each return,
// two FreeRep 0x00575dc0 + epilogue blocks (not an explicit if (rep)).


#include "CXMLSOMSchema.h"
#pragma optimize("t", on)

int CXMLSOMSchema::GetElementTypeIdx(CXStr searchKey)   // 0x005911a0
{
    for (int index = 0; index < ElementTypes.Count; index++) {
        if (ElementTypes.Pages[index >> ElementTypes.PageShift][index & ElementTypes.PageMask].Name.operator==(searchKey)) // 0x00576a70
            return index;
    }
    return -1;
}
#pragma optimize("", on)
