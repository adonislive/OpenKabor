#include "CHashCXStrInt32.h"   // first, before the optimize pragma: its CKeyCXStrValueInt32 dtor copy takes the binary's /Os form (= ~CXStr 0x00402247, fold; CXStr checklist item 15)
// CHashCXStrInt32::Reset (0x005adec0) -- empties every bin (each bin's page vector deletes inline)
// (Mac, MMOBUGS EQClasses.h:2275 void Reset())
#pragma optimize("t", on)

void CHashCXStrInt32::Reset()   // 0x005adec0
{
    int bucketCounter = 0;
    if (Bins.Count > 0) {
        do {
            int bucketIndex = Bins.PageMask & bucketCounter;
            ArrayClass2<CKeyCXStrValueInt32>* currentBucket = &Bins.Pages[bucketCounter >> Bins.PageShift][bucketIndex];
            int elementIdx = 0;
            if (currentBucket->PageCount > 0) {
                do {
                    CKeyCXStrValueInt32* element = currentBucket->Pages[elementIdx];
                    delete[] element;
                    elementIdx++;
                } while (elementIdx < currentBucket->PageCount);
            }
            delete[] currentBucket->Pages;
            currentBucket->Pages = 0;
            currentBucket->PageCount = 0;
            currentBucket->Count = 0;
            bucketCounter++;
        } while (bucketCounter < Bins.Count);
    }
}
// Link-steering item, NOT recovered source: this object emits the keeper copy ??1ArrayClass2<ArrayClass2<CKeyCXStrValueInt32> > (0x005adf60) right after its main
#pragma inline_depth(0)
void tu_context_005adec0_2(ArrayClass2<ArrayClass2<CKeyCXStrValueInt32> >* p) { p->ArrayClass2<ArrayClass2<CKeyCXStrValueInt32> >::~ArrayClass2(); }   // Link-steering item, NOT recovered source
#pragma inline_depth()
