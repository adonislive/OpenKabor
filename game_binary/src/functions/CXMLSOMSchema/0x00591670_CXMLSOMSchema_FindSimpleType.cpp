// CXMLSOMSchema::FindSimpleType (0x00591670)
// The shape of CXMLSOMSchema::FindElementType 0x005915a0; here the fields +0x04..+0x10 and entries 0x2c bytes.


#include "CXMLSOMSchema.h"
#pragma optimize("t", on)

bool CXMLSOMSchema::FindSimpleType(CXStr name)   // 0x00591670
{
    for (int i = 0; i < SimpleTypes.Count; i++) {
        if (SimpleTypes.Pages[i >> SimpleTypes.PageShift][i & SimpleTypes.PageMask].Name.operator==(name)) // 0x00576a70
            return 1;
    }
    return 0;
}
#pragma optimize("", on)
