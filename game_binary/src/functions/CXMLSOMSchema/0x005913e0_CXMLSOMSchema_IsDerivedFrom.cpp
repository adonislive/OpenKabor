// CXMLSOMSchema::IsDerivedFrom (0x005913e0)
// Source shape: the element read as one expression, as CMemoryStream::GetStringSize 0x005c4c90 has it, so the shift loads
// first; the +4 in its own statement keeps the address add out of the load.

#include "Interlocked.h"

#pragma optimize("yt", off)

#include "CXMLSOMSchema.h"
#pragma optimize("t", on)

bool CXMLSOMSchema::IsDerivedFrom(CXStr targetPath, CXStr parentPath)   // 0x005913e0
{
    if (targetPath.operator==(parentPath)) {
        return 1;
    }
    CXStr current(parentPath);
    int idx = GetElementTypeIdx(current);   // 0x005911a0
    while (idx >= 0) {
        // one expression with the array index and the offset, as CMemoryStream::GetStringSize 0x005c4c90 has it
        CXMLSOMElementType* row = &ElementTypes.Pages[idx >> ElementTypes.PageShift][idx & ElementTypes.PageMask];
        current = row->SuperType;   // CXStr::operator=(const CXStr&) 0x00576140
        idx = GetElementTypeIdx(current);   // 0x005911a0
        if (current.operator==(targetPath)) {
            return 1;
        }
    }
    return 0;
}
