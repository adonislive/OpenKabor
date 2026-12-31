// 0x005c4d30 CMemoryStream::GetString(ArrayClass2<CXStr>&) (Mac): empties the array (ArrayClass2<CXStr>::Reset, inline), reads the
// count, then each string (GetString 0x005c4bf0), appended (ArrayClass2<CXStr>::Assure 0x00578880, CXStr::operator= 0x00576140)
// Source shape: a separate count-down counter k for the loop.

#include "Interlocked.h"


#include "ArrayClass2.h"
#include "CMemoryStream.h"
#pragma optimize("t", on)



void CMemoryStream::GetString(ArrayClass2<CXStr>& a)   // 0x005c4d30
{
    a.Reset();   // inline (ArrayClass2.h): delete[] each CXStr page, then the page table
    int stringCount = *(int*)Cursor;
    Cursor += 4;
    if (stringCount > 0) {
        int k = stringCount;
        do {
            CXStr tmp = GetString();   // 0x005c4bf0
            int idx = a.Count;
            if (idx >= 0) {
                int newSize = idx + 1;
                a.Assure(newSize); // 0x00578880
                if (a.Valid) a.Count = newSize;
                if (a.Valid) {
                    a.Pages[idx >> a.PageShift][idx & a.PageMask] = tmp; // 0x00576140
                }
            }
        } while (--k);
    }
}

#pragma optimize("", on)
