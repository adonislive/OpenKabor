// CXMLDataClass::GetStreamSize (0x005a9410) -- the bytes WriteToStream 0x005a9570 writes: the name and the super type
// (CMemoryStream::GetStringSize 0x005c4b40), the two indices, the count (GetNumLeaf 0x005a93b0 is called, its result unused), and for
// each set item its size and its own GetStreamSize (CXMLData slot 1)
// (Mac, MMOBUGS EQClasses.h:4764 int GetStreamSize())
#pragma optimize("t", on)
#include "CXMLDataClass.h"
#include "CMemoryStream.h"

inline CXMLDataPtr& ItemAt(const ArrayClass2<CXMLDataPtr>& a, int i) { return a.Pages[i >> a.PageShift][i & a.PageMask]; }
int CXMLDataClass::GetStreamSize()   // 0x005a9410
{
    int total = CMemoryStream::GetStringSize(Name);
    total = total + CMemoryStream::GetStringSize(SuperType) + 8;
    GetNumLeaf();                                   // 0x005a93b0
    total += 4;
    int i = 0;
    if (Items.Count > 0) {
        do {
            if (ItemAt(Items, i).IsLeaf) {
                total += ItemAt(Items, i).Data->GetStreamSize() + 4;
            }
            i++;
        } while (i < Items.Count);
    }
    return total;
}
