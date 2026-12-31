// 0x00592130 ArrayClass2<CXMLSOMCursor>::Assure -- grows the page table / pages to hold n elements
// The shape of ArrayClass2<SHistoryElement>::Assure 0x00589ca0; the element is 8 bytes (count * 8 + 4).


#pragma optimize("t", on)

// Element (8 B, dtor 0x0040218e -> 0x004023b4: ref-count release that runs the target destructor 0x004023da), INLINE:
// each delete[] brings the target's 4 member states (the original's unwind entries 1-4 have no action). As 0x00591dd0 / 0x0058c480.
#include "CXStr.h"


#include "CXMLSOMCursor.h"
#include "ArrayClass2.h"
#include "CXMLSOMNode.h"
// the original's three dtors inline here (pick any), as 0x0058b070 Init defines them, so the
// delete[] path brings the node's member states into this FuncInfo (out-of-line copies: compiler_generated.txt)
inline CXMLSOMNode::~CXMLSOMNode()   // 0x004023da
{
}
inline CXMLSOMNodePtr::~CXMLSOMNodePtr()   // 0x004023b4
{
    if (this->Node != 0) {
        this->Node->RefCount--;
        CXMLSOMNode* p = this->Node;
        if (p->RefCount <= 0 && p != 0) {
            p->CXMLSOMNode::~CXMLSOMNode(); // 0x004023da
            CXMLSOMNode::operator delete(p); // 0x00591c40
        }
    }
}
inline CXMLSOMCursor::~CXMLSOMCursor()   // 0x0040218e
{
}

// 0x00592130
template<> inline void ArrayClass2<CXMLSOMCursor>::Assure(int newCapacity_)   // 0x00592130 (inline: pick-any, like its callers' copies)
{
    unsigned int newCapacity = (unsigned int)newCapacity_;
    if (this->Valid == 0)
        return;
    if ((int)newCapacity <= 0)
        return;

    int requiredBuckets = ((int)(newCapacity - 1) >> this->PageShift) + 1;

    if (requiredBuckets > this->PageCount) {
        CXMLSOMCursor** newBucketArray = (CXMLSOMCursor**)::operator new(requiredBuckets * 4);  // 0x005c675d
        if (newBucketArray == 0) {
            this->Valid = 0;
        } else {
            int copyIndex = 0;
            if (this->PageCount > 0) {
                do {
                    copyIndex++;
                    newBucketArray[copyIndex - 1] = this->Pages[copyIndex - 1];
                } while (copyIndex < this->PageCount);
            }

            int currentBucketCount = this->PageCount;
            if (currentBucketCount < requiredBuckets) {
                CXMLSOMCursor** newSlot = newBucketArray + currentBucketCount;
                for (; currentBucketCount < requiredBuckets; currentBucketCount++, newSlot++) {
                    CXMLSOMCursor* newBucket = new CXMLSOMCursor[this->PageSize];
                    *newSlot = newBucket;
                    if (newBucket == 0) {
                        this->Valid = 0;
                        break;
                    }
                }
            }

            if (this->Valid != 0) {
                ::operator delete(this->Pages);  // 0x005c63b3
                this->Pages = newBucketArray;
                this->PageCount = requiredBuckets;
            }
        }
    }

    if (this->Valid != 0)
        return;

    int i = 0;
    if (this->PageCount > 0) {
        do {
            CXMLSOMCursor* firstElement = this->Pages[i];
            if (firstElement != 0) {
                delete[] firstElement;
            }
            i++;
        } while (i < this->PageCount);
    }
    ::operator delete(this->Pages);  // 0x005c63b3
    this->Pages = 0;
    this->PageCount = 0;
    this->Count = 0;
}
// Link-steering item, NOT recovered source: eqgame's run after
// Assure holds ArrayClass2<CXMLSOMCursor>::Reset. An implicit instantiation comes at the end of the file, in the default state
// there (measured: the /Os copy; an explicit instantiation here changes nothing), so ArrayClass2.h's generic body is written here
// as an explicit specialization, made where written ("t", like Assure above), + a never-called helper at inline_depth(0)
// (/OPT:REF drops it) that makes this object emit it.
template<> inline void ArrayClass2<CXMLSOMCursor>::Reset()   // 0x005922d0 (ArrayClass2.h's generic Reset body)
{
    for (int i = 0; i < PageCount; i++)
        delete[] Pages[i];
    delete[] Pages;
    Pages = 0;
    PageCount = 0;
    Count = 0;
}
#pragma inline_depth(0)
void tu_context_00592130_1(ArrayClass2<CXMLSOMCursor>* p) { p->Reset(); }   // Link-steering item, NOT recovered source
#pragma inline_depth()
// Link-steering item, NOT recovered source: the pointer makes this object emit Assure's copy; nothing references it, so /OPT:REF drops
// it. This UI member's /INCLUDE key ?key@ArrayClass2_CXMLSOMCursor_Assure_key@@QAEXXZ is no longer a twin function here:
// the de-define step aliases that name onto this object's Assure section, so no copy of ~CXMLSOMNodePtr's code
// joins 0x004023b4's fold group.
#pragma optimize("", on)
__declspec(selectany) void (ArrayClass2<CXMLSOMCursor>::*ArrayClass2_CXMLSOMCursor_Assure_ref)(int) = &ArrayClass2<CXMLSOMCursor>::Assure;
