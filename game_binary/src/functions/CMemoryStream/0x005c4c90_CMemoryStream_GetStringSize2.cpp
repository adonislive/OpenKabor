
// 0x005c4c90 CMemoryStream::GetStringSize(ArrayClass2<CXStr>&) (Mac, static): the array's size in the stream, 4 for the count
// + each string's size (GetStringSize 0x005c4b40)


#include "ArrayClass2.h"   // the string array
#include "CMemoryStream.h"

#pragma optimize("t", on)
int CMemoryStream::GetStringSize(ArrayClass2<CXStr>& a)   // 0x005c4c90
{
    int totalSize = 4;
    int itemIndex = 0;
    if (a.Count > 0) {
        do {
            totalSize += GetStringSize(a.Pages[itemIndex >> a.PageShift][a.PageMask & itemIndex]);   // 0x005c4b40
            itemIndex++;
        } while (itemIndex < a.Count);
    }
    return totalSize;
}
#pragma optimize("", on)
