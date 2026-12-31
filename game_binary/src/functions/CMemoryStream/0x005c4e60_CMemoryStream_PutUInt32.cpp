
// 0x005c4e60 CMemoryStream::PutUInt32(ArrayClass2<int>&) (Mac, there ArrayClass2<unsigned int>&): writes the count, then each value

#include "ArrayClass2.h"   // the array
#include "CMemoryStream.h"


#pragma optimize("t", on)
void CMemoryStream::PutUInt32(ArrayClass2<int>& a) {   // 0x005c4e60
    *(int*)Cursor = a.Count;
    Cursor += 4;
    int* p = (int*)Cursor;
    int i = 0;
    if (a.Count > 0) {
        do {
            int* row = a.Pages[i >> a.PageShift];
            *p = row[i & a.PageMask];
            Cursor += 4;
            i++;
            p = (int*)Cursor;
        } while (i < a.Count);
    }
}
#pragma optimize("", on)
