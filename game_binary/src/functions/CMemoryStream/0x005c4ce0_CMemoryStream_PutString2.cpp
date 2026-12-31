#include "CXStr.h"
#include "CMemoryStream.h"
#include "ArrayClass2.h"   // the string array
// 0x005c4ce0 CMemoryStream::PutString(ArrayClass2<CXStr>&) (Mac): writes the count, then each string (PutString 0x005c4b60)
// Source shape: each element read in place, without a row local.

#pragma optimize("t", on)


void CMemoryStream::PutString(ArrayClass2<CXStr>& a) {   // 0x005c4ce0
    *(int*)Cursor = a.Count;
    Cursor += 4;
    int i = 0;
    if (a.Count > 0) {
        do {
            PutString(a.Pages[i >> a.PageShift][i & a.PageMask]);   // 0x005c4b60
            i++;
        } while (i < a.Count);
    }
}
