// CHashCXStrInt32::CHashCXStrInt32 (0x005adac0) -- its bins' inline ctor, then 4096 bins (the bin array's Assure and
// length set inline)
// (Mac, MMOBUGS EQClasses.h:2272 CHashCXStrInt32())
#include "CHashCXStrInt32.h"   // (kept-copy check): before the pragma, as in the producer 0x005adc80: its inline CKeyCXStrValueInt32 dtor compiles /Os (0x00402247)
template<> inline void ArrayClass2<CKeyCXStrValueInt32>::Reset()   // (kept-copy check): ArrayClass2.h's generic body as an explicit specialization, compiled here /Os like the producer 0x005adc80's copy 0x004021e3 (the dtor below now calls it out of line)
{
    for (int i = 0; i < PageCount; i++)
        delete[] Pages[i];
    delete[] Pages;
    Pages = 0;
    PageCount = 0;
    Count = 0;
}
template<> inline ArrayClass2<CKeyCXStrValueInt32>::~ArrayClass2() { Reset(); }   // (kept-copy check): an explicit specialization, compiled here /Os like the producer 0x005adc80's end-of-file copy (0x00402193: jmp Reset); as the template member it was made at the end of this file under "t"
#pragma optimize("t", on)

CHashCXStrInt32::CHashCXStrInt32()   // 0x005adac0
{
    int requiredBuckets = (0xfff >> Bins.PageShift) + 1;
    if (requiredBuckets > Bins.PageCount) {
        ArrayClass2<CKeyCXStrValueInt32>** newBuffer = (ArrayClass2<CKeyCXStrValueInt32>**)::operator new(requiredBuckets * 4);  // 0x005c675d
        if (newBuffer == 0) {
            Bins.Valid = 0;
        } else {
            int copyIndex = 0;
            if (Bins.PageCount > 0) {
                do {
                    copyIndex++;
                    newBuffer[copyIndex - 1] = Bins.Pages[copyIndex - 1];
                } while (copyIndex < Bins.PageCount);
            }
            int curCount = Bins.PageCount;
            if (curCount < requiredBuckets) {
                ArrayClass2<CKeyCXStrValueInt32>** slot = newBuffer + curCount;
                for (; curCount < requiredBuckets; curCount++, slot++) {
                    ArrayClass2<CKeyCXStrValueInt32>* newBucket = new ArrayClass2<CKeyCXStrValueInt32>[Bins.PageSize];
                    *slot = newBucket;
                    if (newBucket == 0) {
                        Bins.Valid = 0;
                        break;
                    }
                }
            }
            if (Bins.Valid != 0) {
                ::operator delete(Bins.Pages);  // 0x005c63b3
                Bins.Pages = newBuffer;
                Bins.PageCount = requiredBuckets;
            }
        }
    }
    if (Bins.Valid == 0) {
        int i = 0;
        if (Bins.PageCount > 0) {
            do {
                ArrayClass2<CKeyCXStrValueInt32>* bucket = Bins.Pages[i];
                if (bucket != 0) {
                    delete[] bucket;
                }
                i++;
            } while (i < Bins.PageCount);
        }
        ::operator delete(Bins.Pages);  // 0x005c63b3
        Bins.Pages = 0;
        Bins.PageCount = 0;
        Bins.Count = 0;
    }
    if (Bins.Pages != 0) {
        Bins.Count = 0x1000;
    }
}
