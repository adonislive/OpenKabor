#include "CXStr.h"   // first, before any optimize pragma: CXStr's out-of-line ~CXStr / copy ctor take the binary's /Os forms (CXStr checklist item 15)
// 0x00589ca0 ArrayClass2<SHistoryElement>::Assure (Mac Assure(int)), on the stand-in ArrayContainer::resizeArrayCapacity: grows
// CStmlWnd's History (0x14-byte entries) to hold newCapacity entries; AddLinkToHistory 0x00588be0 and UpdateHistoryString 0x00588d10
// call it. The entry's constructor is SHistoryElement::SHistoryElement 0x0058a140, its destructor 0x0058a1c0


#pragma optimize("t", on)

// Source shape: the entry's destructor (0x0058a1c0: the CXStrs at +8 / +0x10) is inline here, so each delete[] has its own unwind
// entry, as eqgame's
// the element's name is the dtor definer's, stub_0x0058a1c0, so this
// file's pick-any dtor copy and its ctor reference resolve to 0x0058a1c0 / 0x0058a140 by name
class Head_1c0 {   // +0, 16 B: the definer's sub-object; its dtor (0x005841e0) destroys the CXStr at +8 -- the element dtor's unwind
public:
    char pad[8];
    CXStr str1;
    char gap[0x10 - 0x0c];
};
struct stub_0x0058a1c0 {   // the definer SHistoryElement/0x0058a1c0's layout
    Head_1c0 head;   // +0 (pad, str1 @8, gap)
    CXStr str2;      // +0x10
    stub_0x0058a1c0();
    ~stub_0x0058a1c0() {}
};

// Left on purpose: ArrayClass2<SHistoryElement>::Assure (this file's name), defined on ArrayContainer under the link
// name name_va.txt gives it (?resizeArrayCapacity@ArrayContainer@@QAEXI@Z) and read through the view HistoryTable_v: SHistoryElement
// has no class definition in include/, so ArrayClass2.h's member cannot be instantiated for it yet.
struct HistoryTable_v {
    int PageSize;               // +0x00 (ArrayClass2.h's field names)
    unsigned int PageMask;      // +0x04
    int PageShift;              // +0x08
    stub_0x0058a1c0** Pages;    // +0x0c
    int Count;                  // +0x10
    int PageCount;              // +0x14
    char Valid;                 // +0x18

    void resizeArrayCapacity(unsigned int newCapacity);
};

// 0x00589ca0
#include "ArrayContainer.h"
void ArrayContainer::resizeArrayCapacity(unsigned int newCapacity)   // 0x00589ca0
{
    if (((HistoryTable_v*)this)->Valid == 0)
        return;
    if ((int)newCapacity <= 0)
        return;

    int requiredBuckets = ((int)(newCapacity - 1) >> ((HistoryTable_v*)this)->PageShift) + 1;

    if (requiredBuckets > ((HistoryTable_v*)this)->PageCount) {
        stub_0x0058a1c0** newBucketArray = (stub_0x0058a1c0**)::operator new(requiredBuckets * 4);  // 0x005c675d
        if (newBucketArray == 0) {
            ((HistoryTable_v*)this)->Valid = 0;
        } else {
            int copyIndex = 0;
            if (((HistoryTable_v*)this)->PageCount > 0) {
                do {
                    copyIndex++;
                    newBucketArray[copyIndex - 1] = ((HistoryTable_v*)this)->Pages[copyIndex - 1];
                } while (copyIndex < ((HistoryTable_v*)this)->PageCount);
            }

            int currentBucketCount = ((HistoryTable_v*)this)->PageCount;
            if (currentBucketCount < requiredBuckets) {
                stub_0x0058a1c0** newSlot = newBucketArray + currentBucketCount;
                for (; currentBucketCount < requiredBuckets; currentBucketCount++, newSlot++) {
                    stub_0x0058a1c0* newBucket = new stub_0x0058a1c0[((HistoryTable_v*)this)->PageSize];
                    *newSlot = newBucket;
                    if (newBucket == 0) {
                        ((HistoryTable_v*)this)->Valid = 0;
                        break;
                    }
                }
            }

            if (((HistoryTable_v*)this)->Valid != 0) {
                ::operator delete(((HistoryTable_v*)this)->Pages);  // 0x005c63b3
                ((HistoryTable_v*)this)->Pages = newBucketArray;
                ((HistoryTable_v*)this)->PageCount = requiredBuckets;
            }
        }
    }

    if (((HistoryTable_v*)this)->Valid != 0)
        return;

    int i = 0;
    if (((HistoryTable_v*)this)->PageCount > 0) {
        do {
            stub_0x0058a1c0* firstElement = ((HistoryTable_v*)this)->Pages[i];
            if (firstElement != 0) {
                delete[] firstElement;
            }
            i++;
        } while (i < ((HistoryTable_v*)this)->PageCount);
    }
    ::operator delete(((HistoryTable_v*)this)->Pages);  // 0x005c63b3
    ((HistoryTable_v*)this)->Pages = 0;
    ((HistoryTable_v*)this)->PageCount = 0;
    ((HistoryTable_v*)this)->Count = 0;
}

#pragma optimize("", on)
