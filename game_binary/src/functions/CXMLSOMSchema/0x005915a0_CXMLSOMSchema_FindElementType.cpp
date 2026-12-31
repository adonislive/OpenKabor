// CXMLSOMSchema::FindElementType (0x005915a0)
// The shape of CXMLSOMElementType::GetItemIdx 0x005910e0 (the by-value CXStr, the pages[i >> shift][i & mask] loop, inline
// SEH under "t"); here the fields +0x20..+0x2c, entries 0x70 bytes, a bool result.


#include "CXMLSOMSchema.h"
#pragma optimize("t", on)

bool CXMLSOMSchema::FindElementType(CXStr name)   // 0x005915a0
{
    for (int i = 0; i < ElementTypes.Count; i++) {
        if (ElementTypes.Pages[i >> ElementTypes.PageShift][i & ElementTypes.PageMask].Name.operator==(name)) // 0x00576a70
            return 1;
    }
    return 0;
}
#pragma optimize("", on)
