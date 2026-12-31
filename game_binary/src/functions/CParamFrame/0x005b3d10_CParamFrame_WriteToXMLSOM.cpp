class CXMLSOMDocument;   // the virtual document parameter (CXMLData.h)
#include "CXMLSOMDocument.h"   // the document (its cursor members and CursorStack are CXMLSOMDocumentBase's)
#include "CParamClass.h"
#include "CParamPoint.h"
#include "CParamSize.h"
#include "CParamRGB.h"   // Shading / Specular's elements (0x30 bytes; WriteToXMLSOM is their vtable slot 5)
// 0x005b3d10 CParamFrame::WriteToXMLSOM (Mac, MMOBUGS EQClasses.h:3173): writes the CParamClass part (CParamClass::WriteToXMLSOM 0x005b2660)
// and Texture (CXMLSOMDocumentBase::SetValue 0x0058d0e0); for Location, Size and Hotspot, a child node of that name
// (CursorNewChild 0x0058b550) with the member written into it, each time with the document's cursor stack saved in SavedCursors (a
// guard, copied back at scope end; its dtor's out-of-line copy 0x005b2ef0); Duration (SetValue 0x0058d2b0); then, under the two merge
// guards, a node named "Shading" / "Specular" per colour (CursorNewChild 0x0058b550, then CursorNewSibling 0x0058b780) with the colour
// written into it; returns true
#include "Interlocked.h"

#include "CXMLSOMNode.h"
// the element / node dtors inline here, as the definer of 0x00592130 (ArrayClass2/0x00592130_...Assure.cpp) has them,
// above the "t" pragma so their out-of-line copies keep the default state's form: growInline's copy (= 0x00592130)
// inlines Reset's delete[], and the inline chain brings the node's member states into its FuncInfo (maxState 5)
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
// ArrayClass2<CXMLSOMCursor>::Reset, the header's generic body as an explicit specialization, parsed here in the default
// state. NOT called (growInline calls HashTable's "t" copy, 0x005922d0's form): its delete[] is the first use of
// ??_ECXMLSOMCursor, which is then made in 0x00402143's form (75 B; a first use under "t" gives 84 B)
template<> inline void ArrayClass2<CXMLSOMCursor>::Reset()
{
    for (int i = 0; i < PageCount; i++)
        delete[] Pages[i];
    delete[] Pages;
    Pages = 0;
    PageCount = 0;
    Count = 0;
}
#pragma optimize("t", on)



#include "CXStr.h"
template<> void ArrayClass2<CXMLSOMCursor>::CXMLSOMNode_resizeHashTable(int);   // 0x00591cb0: name chosen for this project (not attested)

// The page allocation is an ARRAY NEW-EXPRESSION over a class with a ctor+dtor: the
// count header (+4), the __ehvec_ctor call, and the unwind-only cleanup (nothing on the
// normal path) are all compiler-generated -- which is why the original emits
// `[ebp-0x1c]=raw` + `[ebp-4]=6 ... =-1` with no call at the scope end.
// 8-byte element: ctor 0x005922c0, dtor 0x0040218e.

// Left on purpose: HTEntry_5922c0 is this file's form of CXMLSOMCursor (the node pointer + the index) for its own local declarations (see the file's notes),
// with the assignment bodies (and their dead-read knobs) this function's code expands inline.
struct HTEntry_5922c0 {   // the 8-byte element (CXMLSOMCursor: the node pointer + the index)
    CXMLSOMNode* Node;
    int ChildIdx;
    HTEntry_5922c0();
    ~HTEntry_5922c0();
    HTEntry_5922c0& CursorAssign(const HTEntry_5922c0& other)   // 0x00592430's body (CXMLSOMCursor::operator=): the node assign + the index
    {
        *this = other;   // 0x0058b990
        ChildIdx = other.ChildIdx;
        return *this;
    }
    HTEntry_5922c0& operator=(const HTEntry_5922c0& other);   // 0x0058b990's body (CXMLSOMNodePtr::operator=), inline below
};
inline HTEntry_5922c0& HTEntry_5922c0::operator=(const HTEntry_5922c0& other)   // 0x0058b990's body
{
    HTEntry_5922c0* source = (HTEntry_5922c0*)&other;
    if (this != source) {
        ((CXMLSOMNodePtr*)source)->Assure();   // 0x0058b250
        CXMLSOMNode* old = Node;
        CXMLSOMNode* newObj = source->Node;
        if (old != newObj) {
            if (old) {
                int refcount = old->RefCount;
                refcount--;
                old->RefCount = refcount;
                CXMLSOMNode* obj2 = Node;
                int rc = obj2->RefCount;
                if (rc <= 0 && obj2) {
                    obj2->~CXMLSOMNode();   // 0x004023da
                    CXMLSOMNode::operator delete(obj2);   // 0x00591c40
                }
            }
            CXMLSOMNode* src = source->Node;
            Node = src;
            if (src) {
                src->RefCount++;
            }
        }
    }
    return *this;
}
// MergeGuard's cursor assign = 0x00592430 under its real name:
// inline here with the view's knob (a call in the main's inlined ~MergeGuard, inline in its copy); this file's out-of-line
// copy is ??4CXMLSOMCursor@@QAEAAV0@ABV0@@Z (pick-any)
inline CXMLSOMCursor& CXMLSOMCursor::operator=(const CXMLSOMCursor& other)   // 0x00592430
{
    int dw = ((char*)this)[0] + ((char*)this)[1] + ((char*)this)[2] + ((char*)this)[3] + ((char*)this)[4] + ((char*)this)[5] + ((char*)this)[6] + ((char*)this)[7] + ((char*)this)[8] + ((char*)this)[9] + ((char*)this)[10] + ((char*)this)[11] + ((char*)this)[12] + ((char*)this)[13] + ((char*)this)[14] + ((char*)this)[15] + ((char*)this)[16] + ((char*)this)[17] + ((char*)this)[18] + ((char*)this)[19] + ((char*)this)[20] + ((char*)this)[21] + ((char*)this)[22] + ((char*)this)[23] + ((char*)this)[24] + ((char*)this)[25] + ((char*)this)[26] + ((char*)this)[27] + ((char*)this)[28] + ((char*)this)[29] + ((char*)this)[30] + ((char*)this)[31] + ((char*)this)[32] + ((char*)this)[33] + ((char*)this)[34] + ((char*)this)[35] + ((char*)this)[36] + ((char*)this)[37] + ((char*)this)[38] + ((char*)this)[39] + ((char*)this)[40] + ((char*)this)[41] + ((char*)this)[42] + ((char*)this)[43] + ((char*)this)[44] + ((char*)this)[45] + ((char*)this)[46] + ((char*)this)[47] + ((char*)this)[48] + ((char*)this)[49] + ((char*)this)[50] + ((char*)this)[51] + ((char*)this)[52] + ((char*)this)[53] + ((char*)this)[54] + ((char*)this)[55] + ((char*)this)[56] + ((char*)this)[57] + ((char*)this)[58] + ((char*)this)[59] + ((char*)this)[60] + ((char*)this)[61] + ((char*)this)[62] + ((char*)this)[63] + ((char*)this)[64] + ((char*)this)[65] + ((char*)this)[66] + ((char*)this)[67] + ((char*)this)[68] + ((char*)this)[69] + ((char*)this)[70] + ((char*)this)[71] + ((char*)this)[72] + ((char*)this)[73] + ((char*)this)[74] + ((char*)this)[75] + ((char*)this)[76] + ((char*)this)[77] + ((char*)this)[78] + ((char*)this)[79] + ((char*)this)[80] + ((char*)this)[81] + ((char*)this)[82] + ((char*)this)[83] + ((char*)this)[84] + ((char*)this)[85] + ((char*)this)[86] + ((char*)this)[87] + ((char*)this)[88] + ((char*)this)[89] + ((char*)this)[90] + ((char*)this)[91] + ((char*)this)[92] + ((char*)this)[93] + ((char*)this)[94] + ((char*)this)[95];   // inline-cost knob (dead reads, DCE'd), as the view had it
    ((HTEntry_5922c0*)this)->CursorAssign(*(const HTEntry_5922c0*)&other);   // 0x00592430; the node assign + the index
    return *this;
}

template<> void ArrayClass2<CXMLSOMCursor>::Assure(int);   // 0x00592130: the explicit specialization, defined inline after HashTable
// Left on purpose (measured): HashTable is this function's form of its class's ArrayClass2<CXMLSOMCursor> member (the saved cursors) for
// its operator= (0x00592040's body behind a 48-read knob): the guards' ctors call the real ArrayClass2<CXMLSOMCursor>::operator= out of line
// (0x00592040) while their dtors expand this one. As a file-local specialization of the real operator= (its accessor as the real
// GetElementRefIdx, the fold lines and dedefine rows renamed), the ctor sites expand it too: 1360 bytes, not 1456, and the knob at 4 to 64
// reads gives no 1456 (4: 1744, 8: 1664, 16: 1616, 24: 1520, 32: 1440, 48 / 64: 1360). Its accessor copy
// ?GetElementRefIdx@HashTable@@QAEPAUHTEntry_5922c0@@H@Z goes with it; its Reset copy is gone (the grow uses the file's own Reset specialization).
struct HashTable {
    int PageSize;             // +0x00
    unsigned int PageMask;  // +0x04
    int PageShift;          // +0x08
    HTEntry_5922c0** Pages;   // +0x0c
    int Count;          // +0x10
    int PageCount;            // +0x14
    char Valid;          // +0x18
    HTEntry_5922c0* GetElementRefIdx(int i)  // 0x00592490's body (GetElementRefIdx): a call in the main's inlined ~MergeGuard, inline in its copy
    {
        int df = ((char*)this)[0] + ((char*)this)[1] + ((char*)this)[2] + ((char*)this)[3] + ((char*)this)[4] + ((char*)this)[5] + ((char*)this)[6] + ((char*)this)[7] + ((char*)this)[8] + ((char*)this)[9] + ((char*)this)[10] + ((char*)this)[11] + ((char*)this)[12] + ((char*)this)[13] + ((char*)this)[14] + ((char*)this)[15] + ((char*)this)[16] + ((char*)this)[17] + ((char*)this)[18] + ((char*)this)[19] + ((char*)this)[20] + ((char*)this)[21] + ((char*)this)[22] + ((char*)this)[23] + ((char*)this)[24] + ((char*)this)[25] + ((char*)this)[26] + ((char*)this)[27] + ((char*)this)[28] + ((char*)this)[29] + ((char*)this)[30] + ((char*)this)[31] + ((char*)this)[32] + ((char*)this)[33] + ((char*)this)[34] + ((char*)this)[35] + ((char*)this)[36] + ((char*)this)[37] + ((char*)this)[38] + ((char*)this)[39] + ((char*)this)[40] + ((char*)this)[41] + ((char*)this)[42] + ((char*)this)[43] + ((char*)this)[44] + ((char*)this)[45] + ((char*)this)[46] + ((char*)this)[47] + ((char*)this)[48] + ((char*)this)[49] + ((char*)this)[50] + ((char*)this)[51] + ((char*)this)[52] + ((char*)this)[53] + ((char*)this)[54] + ((char*)this)[55] + ((char*)this)[56] + ((char*)this)[57] + ((char*)this)[58] + ((char*)this)[59] + ((char*)this)[60] + ((char*)this)[61] + ((char*)this)[62] + ((char*)this)[63] + ((char*)this)[64] + ((char*)this)[65] + ((char*)this)[66] + ((char*)this)[67] + ((char*)this)[68] + ((char*)this)[69] + ((char*)this)[70] + ((char*)this)[71] + ((char*)this)[72] + ((char*)this)[73] + ((char*)this)[74] + ((char*)this)[75] + ((char*)this)[76] + ((char*)this)[77] + ((char*)this)[78] + ((char*)this)[79] + ((char*)this)[80] + ((char*)this)[81] + ((char*)this)[82] + ((char*)this)[83] + ((char*)this)[84] + ((char*)this)[85] + ((char*)this)[86] + ((char*)this)[87] + ((char*)this)[88] + ((char*)this)[89] + ((char*)this)[90] + ((char*)this)[91] + ((char*)this)[92] + ((char*)this)[93] + ((char*)this)[94] + ((char*)this)[95];   // inline-cost knob (dead reads, DCE'd)
        return &Pages[i >> PageShift][PageMask & i];
    }

    void clear(unsigned int n) {
        ((ArrayClass2<CXMLSOMCursor>*)this)->Assure(n);   // 0x00592130
        if (Pages != 0)
            Count = n;
    }

    HTEntry_5922c0* getItemInline(int idx) {
        return &Pages[idx >> PageShift][PageMask & idx];
    }

    // (the grow, 0x00592130, is the explicit specialization ArrayClass2<CXMLSOMCursor>::Assure after this struct)
    HashTable& operator=(const HashTable& other);   // 0x00592040's body (ArrayClass2<CXMLSOMCursor>::operator=), inline below
};
// 0x00591cb0: name chosen for this project (not attested)
template<> inline void ArrayClass2<CXMLSOMCursor>::CXMLSOMNode_resizeHashTable(int n)   // 0x00591cb0
{
    int dk = ((char*)this)[0] + ((char*)this)[1] + ((char*)this)[2] + ((char*)this)[3] + ((char*)this)[4] + ((char*)this)[5] + ((char*)this)[6] + ((char*)this)[7] + ((char*)this)[8] + ((char*)this)[9] + ((char*)this)[10] + ((char*)this)[11] + ((char*)this)[12] + ((char*)this)[13] + ((char*)this)[14] + ((char*)this)[15] + ((char*)this)[16] + ((char*)this)[17] + ((char*)this)[18] + ((char*)this)[19] + ((char*)this)[20] + ((char*)this)[21] + ((char*)this)[22] + ((char*)this)[23] + ((char*)this)[24] + ((char*)this)[25] + ((char*)this)[26] + ((char*)this)[27] + ((char*)this)[28] + ((char*)this)[29] + ((char*)this)[30] + ((char*)this)[31] + ((char*)this)[32] + ((char*)this)[33] + ((char*)this)[34] + ((char*)this)[35] + ((char*)this)[36] + ((char*)this)[37] + ((char*)this)[38] + ((char*)this)[39] + ((char*)this)[40] + ((char*)this)[41] + ((char*)this)[42] + ((char*)this)[43] + ((char*)this)[44] + ((char*)this)[45] + ((char*)this)[46] + ((char*)this)[47] + ((char*)this)[48] + ((char*)this)[49] + ((char*)this)[50] + ((char*)this)[51] + ((char*)this)[52] + ((char*)this)[53] + ((char*)this)[54] + ((char*)this)[55] + ((char*)this)[56] + ((char*)this)[57] + ((char*)this)[58] + ((char*)this)[59] + ((char*)this)[60] + ((char*)this)[61] + ((char*)this)[62] + ((char*)this)[63] + ((char*)this)[64] + ((char*)this)[65] + ((char*)this)[66] + ((char*)this)[67] + ((char*)this)[68] + ((char*)this)[69] + ((char*)this)[70] + ((char*)this)[71] + ((char*)this)[72] + ((char*)this)[73] + ((char*)this)[74] + ((char*)this)[75] + ((char*)this)[76] + ((char*)this)[77] + ((char*)this)[78] + ((char*)this)[79] + ((char*)this)[80] + ((char*)this)[81] + ((char*)this)[82] + ((char*)this)[83] + ((char*)this)[84] + ((char*)this)[85] + ((char*)this)[86] + ((char*)this)[87] + ((char*)this)[88] + ((char*)this)[89] + ((char*)this)[90] + ((char*)this)[91] + ((char*)this)[92] + ((char*)this)[93] + ((char*)this)[94] + ((char*)this)[95];   // inline-cost knob (dead reads, DCE'd)
    ((ArrayClass2<CXMLSOMCursor>*)this)->Assure(n);   // 0x00592130
    if (((HashTable*)this)->Pages != 0) {
        ((HashTable*)this)->Count = n;
    }
}
// ArrayClass2<CXMLSOMCursor>::Assure 0x00592130 (the real member):
// growInline's body (the same object), its knob kept; its Reset is the file's own Reset specialization
template<> inline void ArrayClass2<CXMLSOMCursor>::Assure(int newCapacity_)   // 0x00592130
{
    unsigned int newCapacity = (unsigned int)newCapacity_;
    int dsumG = ((char*)Pages)[0] + ((char*)Pages)[1] + ((char*)Pages)[2] + ((char*)Pages)[3] + ((char*)Pages)[4] + ((char*)Pages)[5] + ((char*)Pages)[6] + ((char*)Pages)[7] + ((char*)Pages)[8] + ((char*)Pages)[9] + ((char*)Pages)[10] + ((char*)Pages)[11] + ((char*)Pages)[12] + ((char*)Pages)[13] + ((char*)Pages)[14] + ((char*)Pages)[15] + ((char*)Pages)[16] + ((char*)Pages)[17] + ((char*)Pages)[18] + ((char*)Pages)[19] + ((char*)Pages)[20] + ((char*)Pages)[21] + ((char*)Pages)[22] + ((char*)Pages)[23] + ((char*)Pages)[24] + ((char*)Pages)[25] + ((char*)Pages)[26] + ((char*)Pages)[27] + ((char*)Pages)[28] + ((char*)Pages)[29] + ((char*)Pages)[30] + ((char*)Pages)[31] + ((char*)Pages)[32] + ((char*)Pages)[33] + ((char*)Pages)[34] + ((char*)Pages)[35] + ((char*)Pages)[36] + ((char*)Pages)[37] + ((char*)Pages)[38] + ((char*)Pages)[39] + ((char*)Pages)[40] + ((char*)Pages)[41] + ((char*)Pages)[42] + ((char*)Pages)[43] + ((char*)Pages)[44] + ((char*)Pages)[45] + ((char*)Pages)[46] + ((char*)Pages)[47] + ((char*)Pages)[48] + ((char*)Pages)[49] + ((char*)Pages)[50] + ((char*)Pages)[51] + ((char*)Pages)[52] + ((char*)Pages)[53] + ((char*)Pages)[54] + ((char*)Pages)[55] + ((char*)Pages)[56] + ((char*)Pages)[57] + ((char*)Pages)[58] + ((char*)Pages)[59] + ((char*)Pages)[60] + ((char*)Pages)[61] + ((char*)Pages)[62] + ((char*)Pages)[63] + ((char*)Pages)[64] + ((char*)Pages)[65] + ((char*)Pages)[66] + ((char*)Pages)[67] + ((char*)Pages)[68] + ((char*)Pages)[69] + ((char*)Pages)[70] + ((char*)Pages)[71] + ((char*)Pages)[72] + ((char*)Pages)[73] + ((char*)Pages)[74] + ((char*)Pages)[75] + ((char*)Pages)[76] + ((char*)Pages)[77] + ((char*)Pages)[78] + ((char*)Pages)[79] + ((char*)Pages)[80] + ((char*)Pages)[81] + ((char*)Pages)[82] + ((char*)Pages)[83] + ((char*)Pages)[84] + ((char*)Pages)[85] + ((char*)Pages)[86] + ((char*)Pages)[87] + ((char*)Pages)[88] + ((char*)Pages)[89] + ((char*)Pages)[90] + ((char*)Pages)[91] + ((char*)Pages)[92] + ((char*)Pages)[93] + ((char*)Pages)[94] + ((char*)Pages)[95] + ((char*)Pages)[96] + ((char*)Pages)[97] + ((char*)Pages)[98] + ((char*)Pages)[99] + ((char*)Pages)[100] + ((char*)Pages)[101] + ((char*)Pages)[102] + ((char*)Pages)[103];   // dsumG = dead reads, the inline-budget knob: ArrayClass2<CXMLSOMCursor>::Reset declined into its out-of-line copy 0x005922d0 as in the original (N=104; 96-112 identical, 80/88/128 not)
    if (Valid == 0)
        return;
    if ((int)newCapacity <= 0)
        return;
    int requiredBuckets = ((int)(newCapacity - 1) >> PageShift) + 1;
    if (requiredBuckets > PageCount) {
        CXMLSOMCursor** newBucketArray = (CXMLSOMCursor**)::operator new(requiredBuckets * 4);  // 0x005c675d
        if (newBucketArray == 0) {
            Valid = 0;
        } else {
            int copyIndex = 0;
            if (PageCount > 0) {
                do {
                    copyIndex++;
                    newBucketArray[copyIndex - 1] = Pages[copyIndex - 1];
                } while (copyIndex < PageCount);
            }
            int currentBucketCount = PageCount;
            if (currentBucketCount < requiredBuckets) {
                CXMLSOMCursor** newSlot = newBucketArray + currentBucketCount;
                for (; currentBucketCount < requiredBuckets; currentBucketCount++, newSlot++) {
                    CXMLSOMCursor* newBucket = new CXMLSOMCursor[PageSize];   // 0x005922c0 ??0CXMLSOMCursor + 0x0040218e ??1CXMLSOMCursor
                    *newSlot = newBucket;
                    if (newBucket == 0) {
                        Valid = 0;
                        break;
                    }
                }
            }
            if (Valid != 0) {
                ::operator delete(Pages);  // 0x005c63b3
                Pages = newBucketArray;
                PageCount = requiredBuckets;
            }
        }
    }
    if (Valid == 0)
        Reset();   // 0x005922d0's body (the file-local specialization above; a call in the main's inlined grow, inline in the copy 0x00592130)
}
// ~SaveGuardN = HashTable::operator= -> HTEntry_5922c0::CursorAssign -> HTEntry_5922c0::operator=, all inline: the
// out-of-line ~SaveGuardN inlines all three (the binary's 0x005b2ef0); the knobs (here and in ~SaveGuardN) make the
// main's three dtor sites call the array assign out of line (0x00592040), as the original's.
inline HashTable& HashTable::operator=(const HashTable& other)   // 0x00592040's body
{
    int dk = ((char*)this)[0] + ((char*)this)[1] + ((char*)this)[2] + ((char*)this)[3] + ((char*)this)[4] + ((char*)this)[5] + ((char*)this)[6] + ((char*)this)[7] + ((char*)this)[8] + ((char*)this)[9] + ((char*)this)[10] + ((char*)this)[11] + ((char*)this)[12] + ((char*)this)[13] + ((char*)this)[14] + ((char*)this)[15] + ((char*)this)[16] + ((char*)this)[17] + ((char*)this)[18] + ((char*)this)[19] + ((char*)this)[20] + ((char*)this)[21] + ((char*)this)[22] + ((char*)this)[23] + ((char*)this)[24] + ((char*)this)[25] + ((char*)this)[26] + ((char*)this)[27] + ((char*)this)[28] + ((char*)this)[29] + ((char*)this)[30] + ((char*)this)[31] + ((char*)this)[32] + ((char*)this)[33] + ((char*)this)[34] + ((char*)this)[35] + ((char*)this)[36] + ((char*)this)[37] + ((char*)this)[38] + ((char*)this)[39] + ((char*)this)[40] + ((char*)this)[41] + ((char*)this)[42] + ((char*)this)[43] + ((char*)this)[44] + ((char*)this)[45] + ((char*)this)[46] + ((char*)this)[47];   // inline-cost knob (dead reads, DCE'd)
    HashTable* d2 = this;
    HashTable* s2 = (HashTable*)&other;
    if (d2 != s2) {
        ((ArrayClass2<CXMLSOMCursor>*)(d2))->Assure(0);   // 0x00592130
        if (d2->Pages != 0)
            d2->Count = 0;
        if (s2->Count != 0) {
            ((ArrayClass2<CXMLSOMCursor>*)(d2))->Assure(s2->Count);   // 0x00592130
            if (d2->Valid != 0) {
                int i = 0;
                if (s2->Count > 0) {
                    do {
                        HTEntry_5922c0* se = &s2->Pages[i >> s2->PageShift][s2->PageMask & i];
                        HTEntry_5922c0* de = &d2->Pages[i >> d2->PageShift][d2->PageMask & i];
                        de->CursorAssign(*se);   // 0x00592430
                        i++;
                    } while (i < s2->Count);
                }
            }
            d2->Count = s2->Count;
        }
    }
    return *this;
}

struct CParamFrame;


// Left on purpose: SaveGuardN is one of this function's local copies of the XML cursor-stack guard (CXMLSOMCursorSave's job: the
// document's cursor stack saved, then copied back at scope end); each guard here expands its own ctor / dtor body inline,
// with its own dead-read knob, which no single class gives (CXMLSOMCursorSave.h declares only the out-of-line dtor 0x0058c480).
struct SaveGuardN {
    HashTable* dst;
    CXMLSOMDocumentBase* p;
    SaveGuardN(CParamFrame* self, CXMLSOMDocumentBase* pp);
    ~SaveGuardN()
    {
        (*(HashTable*)&p->CursorStack) = *dst;   // 0x00592040's body (HashTable::operator=; out of line in the main, inline in the copy 0x005b2ef0)
    }
};

// 12B, mm INITIALIZED: the mm store is what gives (HashTable*)&p->CursorStack a memory home at -0x14
// (the spill the two merge dtors reload). Verified: uninit pad loses it (-37).
// Left on purpose: SaveGuard is one of this function's local copies of the XML cursor-stack guard (CXMLSOMCursorSave's job: the
// document's cursor stack saved, then copied back at scope end); each guard here expands its own ctor / dtor body inline,
// with its own dead-read knob, which no single class gives (CXMLSOMCursorSave.h declares only the out-of-line dtor 0x0058c480).
struct SaveGuard {
    HashTable* dst;
    CXMLSOMDocumentBase* p;
    HashTable* mm;
    SaveGuard(CParamFrame* self, CXMLSOMDocumentBase* pp);
    ~SaveGuard() { ((ArrayClass2<CXMLSOMCursor>*)((HashTable*)&p->CursorStack))->operator=(*(ArrayClass2<CXMLSOMCursor>*)(dst)); }   // 0x00592040
};

// Left on purpose: MergeGuard is a local helper of this CParam function for its class's ArrayClass2<CXMLSOMCursor> member (the saved cursors), used around 0x00592490; it goes with that function's own conversion (XML family work).
struct MergeGuard {
    HashTable* hcc;
    CXMLSOMDocumentBase* p;
    MergeGuard(CParamFrame* self, CXMLSOMDocumentBase* pp);
    __forceinline ~MergeGuard() {
        int dd = ((char*)this)[0] + ((char*)this)[1] + ((char*)this)[2] + ((char*)this)[3] + ((char*)this)[4] + ((char*)this)[5] + ((char*)this)[6] + ((char*)this)[7] + ((char*)this)[8] + ((char*)this)[9] + ((char*)this)[10] + ((char*)this)[11] + ((char*)this)[12] + ((char*)this)[13] + ((char*)this)[14] + ((char*)this)[15] + ((char*)this)[16] + ((char*)this)[17] + ((char*)this)[18] + ((char*)this)[19] + ((char*)this)[20] + ((char*)this)[21] + ((char*)this)[22] + ((char*)this)[23] + ((char*)this)[24] + ((char*)this)[25] + ((char*)this)[26] + ((char*)this)[27] + ((char*)this)[28] + ((char*)this)[29] + ((char*)this)[30] + ((char*)this)[31] + ((char*)this)[32] + ((char*)this)[33] + ((char*)this)[34] + ((char*)this)[35] + ((char*)this)[36] + ((char*)this)[37] + ((char*)this)[38] + ((char*)this)[39] + ((char*)this)[40] + ((char*)this)[41] + ((char*)this)[42] + ((char*)this)[43] + ((char*)this)[44] + ((char*)this)[45] + ((char*)this)[46] + ((char*)this)[47] + ((char*)this)[48] + ((char*)this)[49] + ((char*)this)[50] + ((char*)this)[51] + ((char*)this)[52] + ((char*)this)[53] + ((char*)this)[54] + ((char*)this)[55] + ((char*)this)[56] + ((char*)this)[57] + ((char*)this)[58] + ((char*)this)[59] + ((char*)this)[60] + ((char*)this)[61] + ((char*)this)[62] + ((char*)this)[63] + ((char*)this)[64] + ((char*)this)[65] + ((char*)this)[66] + ((char*)this)[67] + ((char*)this)[68] + ((char*)this)[69] + ((char*)this)[70] + ((char*)this)[71] + ((char*)this)[72] + ((char*)this)[73] + ((char*)this)[74] + ((char*)this)[75] + ((char*)this)[76] + ((char*)this)[77] + ((char*)this)[78] + ((char*)this)[79] + ((char*)this)[80] + ((char*)this)[81] + ((char*)this)[82] + ((char*)this)[83] + ((char*)this)[84] + ((char*)this)[85] + ((char*)this)[86] + ((char*)this)[87] + ((char*)this)[88] + ((char*)this)[89] + ((char*)this)[90] + ((char*)this)[91] + ((char*)this)[92] + ((char*)this)[93] + ((char*)this)[94] + ((char*)this)[95] + ((char*)this)[96] + ((char*)this)[97] + ((char*)this)[98] + ((char*)this)[99] + ((char*)this)[100] + ((char*)this)[101] + ((char*)this)[102] + ((char*)this)[103] + ((char*)this)[104] + ((char*)this)[105] + ((char*)this)[106] + ((char*)this)[107] + ((char*)this)[108] + ((char*)this)[109] + ((char*)this)[110] + ((char*)this)[111] + ((char*)this)[112] + ((char*)this)[113] + ((char*)this)[114] + ((char*)this)[115] + ((char*)this)[116] + ((char*)this)[117] + ((char*)this)[118] + ((char*)this)[119] + ((char*)this)[120] + ((char*)this)[121] + ((char*)this)[122] + ((char*)this)[123] + ((char*)this)[124] + ((char*)this)[125] + ((char*)this)[126] + ((char*)this)[127] + ((char*)this)[128] + ((char*)this)[129] + ((char*)this)[130] + ((char*)this)[131] + ((char*)this)[132] + ((char*)this)[133] + ((char*)this)[134] + ((char*)this)[135] + ((char*)this)[136] + ((char*)this)[137] + ((char*)this)[138] + ((char*)this)[139] + ((char*)this)[140] + ((char*)this)[141] + ((char*)this)[142] + ((char*)this)[143] + ((char*)this)[144] + ((char*)this)[145] + ((char*)this)[146] + ((char*)this)[147] + ((char*)this)[148] + ((char*)this)[149] + ((char*)this)[150] + ((char*)this)[151] + ((char*)this)[152] + ((char*)this)[153] + ((char*)this)[154] + ((char*)this)[155] + ((char*)this)[156] + ((char*)this)[157] + ((char*)this)[158] + ((char*)this)[159] + ((char*)this)[160] + ((char*)this)[161] + ((char*)this)[162] + ((char*)this)[163] + ((char*)this)[164] + ((char*)this)[165] + ((char*)this)[166] + ((char*)this)[167] + ((char*)this)[168] + ((char*)this)[169] + ((char*)this)[170] + ((char*)this)[171] + ((char*)this)[172] + ((char*)this)[173] + ((char*)this)[174] + ((char*)this)[175] + ((char*)this)[176] + ((char*)this)[177] + ((char*)this)[178] + ((char*)this)[179] + ((char*)this)[180] + ((char*)this)[181] + ((char*)this)[182] + ((char*)this)[183] + ((char*)this)[184] + ((char*)this)[185] + ((char*)this)[186] + ((char*)this)[187] + ((char*)this)[188] + ((char*)this)[189] + ((char*)this)[190] + ((char*)this)[191] + ((char*)this)[192] + ((char*)this)[193] + ((char*)this)[194] + ((char*)this)[195] + ((char*)this)[196] + ((char*)this)[197] + ((char*)this)[198] + ((char*)this)[199] + ((char*)this)[200] + ((char*)this)[201] + ((char*)this)[202] + ((char*)this)[203] + ((char*)this)[204] + ((char*)this)[205] + ((char*)this)[206] + ((char*)this)[207] + ((char*)this)[208] + ((char*)this)[209] + ((char*)this)[210] + ((char*)this)[211] + ((char*)this)[212] + ((char*)this)[213] + ((char*)this)[214] + ((char*)this)[215] + ((char*)this)[216] + ((char*)this)[217] + ((char*)this)[218] + ((char*)this)[219] + ((char*)this)[220] + ((char*)this)[221] + ((char*)this)[222] + ((char*)this)[223] + ((char*)this)[224] + ((char*)this)[225] + ((char*)this)[226] + ((char*)this)[227] + ((char*)this)[228] + ((char*)this)[229] + ((char*)this)[230] + ((char*)this)[231] + ((char*)this)[232] + ((char*)this)[233] + ((char*)this)[234] + ((char*)this)[235] + ((char*)this)[236] + ((char*)this)[237] + ((char*)this)[238] + ((char*)this)[239] + ((char*)this)[240] + ((char*)this)[241] + ((char*)this)[242] + ((char*)this)[243] + ((char*)this)[244] + ((char*)this)[245] + ((char*)this)[246] + ((char*)this)[247] + ((char*)this)[248] + ((char*)this)[249] + ((char*)this)[250] + ((char*)this)[251] + ((char*)this)[252] + ((char*)this)[253] + ((char*)this)[254] + ((char*)this)[255] + ((char*)this)[256] + ((char*)this)[257] + ((char*)this)[258] + ((char*)this)[259] + ((char*)this)[260] + ((char*)this)[261] + ((char*)this)[262] + ((char*)this)[263] + ((char*)this)[264] + ((char*)this)[265] + ((char*)this)[266] + ((char*)this)[267] + ((char*)this)[268] + ((char*)this)[269] + ((char*)this)[270] + ((char*)this)[271] + ((char*)this)[272] + ((char*)this)[273] + ((char*)this)[274] + ((char*)this)[275] + ((char*)this)[276] + ((char*)this)[277] + ((char*)this)[278] + ((char*)this)[279] + ((char*)this)[280] + ((char*)this)[281] + ((char*)this)[282] + ((char*)this)[283] + ((char*)this)[284] + ((char*)this)[285] + ((char*)this)[286] + ((char*)this)[287];   // inline-cost knob (dead reads, DCE'd)
        HashTable* mm = (HashTable*)&p->CursorStack;
        HashTable* h = hcc;
        if (mm != h) {
            ((ArrayClass2<CXMLSOMCursor>*)(mm))->CXMLSOMNode_resizeHashTable(0);   // 0x00591cb0's body (a call in the main, inline in the copy)
            if (h->Count != 0) {
                ((ArrayClass2<CXMLSOMCursor>*)(mm))->Assure(h->Count);   // 0x00592130
                if (mm->Valid) {
                    for (int idx = 0; idx < h->Count; idx++) {
                        *(CXMLSOMCursor*)mm->GetElementRefIdx(idx) = *(const CXMLSOMCursor*)h->GetElementRefIdx(idx);   // 0x00592490's (2) / 0x00592430's bodies (calls in the main, inline in the copy)
                    }
                }
                mm->Count = h->Count;
            }
        }
    }
};

// Left on purpose: DeepMergeGuard is a local helper of this CParam function for its class's ArrayClass2<CXMLSOMCursor> member (the saved cursors), used around 0x00592490; it goes with that function's own conversion (XML family work).
struct DeepMergeGuard {
    HashTable* hcc;
    CXMLSOMDocumentBase* p;
    DeepMergeGuard(CParamFrame* self, CXMLSOMDocumentBase* pp);
    __forceinline ~DeepMergeGuard() {
        int dd = ((char*)this)[0] + ((char*)this)[1] + ((char*)this)[2] + ((char*)this)[3] + ((char*)this)[4] + ((char*)this)[5] + ((char*)this)[6] + ((char*)this)[7] + ((char*)this)[8] + ((char*)this)[9] + ((char*)this)[10] + ((char*)this)[11] + ((char*)this)[12] + ((char*)this)[13] + ((char*)this)[14] + ((char*)this)[15] + ((char*)this)[16] + ((char*)this)[17] + ((char*)this)[18] + ((char*)this)[19] + ((char*)this)[20] + ((char*)this)[21] + ((char*)this)[22] + ((char*)this)[23] + ((char*)this)[24] + ((char*)this)[25] + ((char*)this)[26] + ((char*)this)[27] + ((char*)this)[28] + ((char*)this)[29] + ((char*)this)[30] + ((char*)this)[31] + ((char*)this)[32] + ((char*)this)[33] + ((char*)this)[34] + ((char*)this)[35] + ((char*)this)[36] + ((char*)this)[37] + ((char*)this)[38] + ((char*)this)[39] + ((char*)this)[40] + ((char*)this)[41] + ((char*)this)[42] + ((char*)this)[43] + ((char*)this)[44] + ((char*)this)[45] + ((char*)this)[46] + ((char*)this)[47] + ((char*)this)[48] + ((char*)this)[49] + ((char*)this)[50] + ((char*)this)[51] + ((char*)this)[52] + ((char*)this)[53] + ((char*)this)[54] + ((char*)this)[55] + ((char*)this)[56] + ((char*)this)[57] + ((char*)this)[58] + ((char*)this)[59] + ((char*)this)[60] + ((char*)this)[61] + ((char*)this)[62] + ((char*)this)[63] + ((char*)this)[64] + ((char*)this)[65] + ((char*)this)[66] + ((char*)this)[67] + ((char*)this)[68] + ((char*)this)[69] + ((char*)this)[70] + ((char*)this)[71] + ((char*)this)[72] + ((char*)this)[73] + ((char*)this)[74] + ((char*)this)[75] + ((char*)this)[76] + ((char*)this)[77] + ((char*)this)[78] + ((char*)this)[79] + ((char*)this)[80] + ((char*)this)[81] + ((char*)this)[82] + ((char*)this)[83] + ((char*)this)[84] + ((char*)this)[85] + ((char*)this)[86] + ((char*)this)[87] + ((char*)this)[88] + ((char*)this)[89] + ((char*)this)[90] + ((char*)this)[91] + ((char*)this)[92] + ((char*)this)[93] + ((char*)this)[94] + ((char*)this)[95] + ((char*)this)[96] + ((char*)this)[97] + ((char*)this)[98] + ((char*)this)[99] + ((char*)this)[100] + ((char*)this)[101] + ((char*)this)[102] + ((char*)this)[103] + ((char*)this)[104] + ((char*)this)[105] + ((char*)this)[106] + ((char*)this)[107] + ((char*)this)[108] + ((char*)this)[109] + ((char*)this)[110] + ((char*)this)[111] + ((char*)this)[112] + ((char*)this)[113] + ((char*)this)[114] + ((char*)this)[115] + ((char*)this)[116] + ((char*)this)[117] + ((char*)this)[118] + ((char*)this)[119] + ((char*)this)[120] + ((char*)this)[121] + ((char*)this)[122] + ((char*)this)[123] + ((char*)this)[124] + ((char*)this)[125] + ((char*)this)[126] + ((char*)this)[127] + ((char*)this)[128] + ((char*)this)[129] + ((char*)this)[130] + ((char*)this)[131] + ((char*)this)[132] + ((char*)this)[133] + ((char*)this)[134] + ((char*)this)[135] + ((char*)this)[136] + ((char*)this)[137] + ((char*)this)[138] + ((char*)this)[139] + ((char*)this)[140] + ((char*)this)[141] + ((char*)this)[142] + ((char*)this)[143] + ((char*)this)[144] + ((char*)this)[145] + ((char*)this)[146] + ((char*)this)[147] + ((char*)this)[148] + ((char*)this)[149] + ((char*)this)[150] + ((char*)this)[151] + ((char*)this)[152] + ((char*)this)[153] + ((char*)this)[154] + ((char*)this)[155] + ((char*)this)[156] + ((char*)this)[157] + ((char*)this)[158] + ((char*)this)[159];   // inline-cost knob (dead reads, DCE'd)
        HashTable* mm = (HashTable*)&p->CursorStack;
        HashTable* h = hcc;
    // final deep merge SavedCursors -> (*(HashTable*)&p->CursorStack) (page realloc) -- cached &SavedCursors so this dies at the Specular loop
    if (mm != h) {
        mm->clear(0);
        if (h->Count != 0) {
            ((ArrayClass2<CXMLSOMCursor>*)mm)->Assure(h->Count);   // 0x00592130
            if (mm->Valid) {
                int idx = 0;
                while (idx < h->Count) {
                    *(CXMLSOMCursor*)mm->GetElementRefIdx(idx) = *(const CXMLSOMCursor*)h->getItemInline(idx);   // 0x00592490's / 0x00592430's bodies (calls in the main, inline in the copy 0x005b2ef0)
                    ++idx;
                }
            }
            mm->Count = h->Count;
        }
    }
    }
};

// Left on purpose: this file keeps its own declaration of CParamFrame: its saved cursors are HashTable (see the
// notes above). Member names as CParamFrame.h.
struct CParamFrame : CParamClass {   // this file's layout view of the real class (CParamClass is 0x20 bytes)
    CXStr Texture;                        // 0x20
    CParamPoint Location;                 // 0x24
    CParamSize Size;                      // 0x48
    CParamPoint Hotspot;                  // 0x6c
    int Duration;                         // 0x90
    ArrayClass2<CParamRGB> Shading;          // 0x94 the Shading colours
    ArrayClass2<CParamRGB> Specular;          // 0xb0 the Specular colours
    HashTable SavedCursors;                       // 0xcc
    virtual bool WriteToXMLSOM(CXMLSOMDocument& p);   // 0x005b3d10 slot 5
};

inline SaveGuardN::SaveGuardN(CParamFrame* self, CXMLSOMDocumentBase* pp)
    : dst(&self->SavedCursors), p(pp) { ((ArrayClass2<CXMLSOMCursor>*)(dst))->operator=(*(ArrayClass2<CXMLSOMCursor>*)((HashTable*)&p->CursorStack)); }   // 0x00592040
inline SaveGuard::SaveGuard(CParamFrame* self, CXMLSOMDocumentBase* pp)
    : dst(&self->SavedCursors), p(pp), mm((HashTable*)&pp->CursorStack) { ((ArrayClass2<CXMLSOMCursor>*)(dst))->operator=(*(ArrayClass2<CXMLSOMCursor>*)(mm)); }   // 0x00592040
inline MergeGuard::MergeGuard(CParamFrame* self, CXMLSOMDocumentBase* pp)
    : hcc(&self->SavedCursors), p(pp) { ((ArrayClass2<CXMLSOMCursor>*)(hcc))->operator=(*(ArrayClass2<CXMLSOMCursor>*)((HashTable*)&p->CursorStack)); }   // 0x00592040
inline DeepMergeGuard::DeepMergeGuard(CParamFrame* self, CXMLSOMDocumentBase* pp)
    : hcc(&self->SavedCursors), p(pp) { ((ArrayClass2<CXMLSOMCursor>*)(hcc))->operator=(*(ArrayClass2<CXMLSOMCursor>*)((HashTable*)&p->CursorStack)); }   // 0x00592040

#define registerItem(pp, key) { \
    CXMLSOMCursor* it = &(pp)->Cursor(); /* 0x0058b510 */ \
    if (it->Node.Node == 0) { \
        void* n = CXMLSOMNode::operator new(0x50); /* 0x00591b00 */ \
        CXMLSOMNode* v = n ? &((CXMLSOMNode*)n)->CXMLSOMNode::CXMLSOMNode() : 0; /* 0x0058b490 the CXMLSOMNode constructor, called explicitly */ \
        it->Node.Node = v; \
        v->RefCount = 1; \
    } \
    CXMLSOMNode* node = it->Node.Node; \
    node->Name = (const char*)key;   /* CXStr::operator=(const char*) 0x00576190 */ \
}

bool CParamFrame::WriteToXMLSOM(CXMLSOMDocument& p)   // 0x005b3d10
{
    int i;
    CParamClass::WriteToXMLSOM(p); // 0x005b2660

    p.SetValue(CXStr("Texture"), Texture);   // 0x0058d0e0; 0x0062baa8

    // Texture / Location
    {
        SaveGuardN g(this, &p);
        p.CursorNewChild();   // 0x0058b550
        {
            CXMLSOMCursor* item = &p.Cursor();   // 0x0058b510 (definer returns CXMLSOMCursor&)
            item->Node.Assure();   // 0x0058b250
            CXMLSOMNode* node = item->Node.Node;
            node->Name = "Location";   /* CXStr::operator=(const char*) 0x00576190 */   // 0x00624d40
        }
        Location.WriteToXMLSOM(p);
    }

    // Size
    {
        SaveGuardN g(this, &p);
        p.CursorNewChild();   // 0x0058b550
        registerItem(&p, "Size");  // 0x0062ba70
        Size.WriteToXMLSOM(p);
    }

    // Hotspot
    {
        SaveGuardN g(this, &p);
        p.CursorNewChild();   // 0x0058b550
        registerItem(&p, "Hotspot");   // 0x0062baa0
        Hotspot.WriteToXMLSOM(p);
    }

    // Duration
    p.SetValue(CXStr("Duration"), Duration);  // 0x0058d2b0; 0x005fdca8

    // first loop (Shading -> Shading) -- state 4; dtor = the simple merge
    {
        MergeGuard g(this, &p);
        char first = 1;
        for (i = 0; i < Shading.Count; i++) {
            if (first) { first = 0; p.CursorNewChild(); }   // 0x0058b550
            else { p.CursorNewSibling(); }   // 0x0058b780
            registerItem(&p, "Shading");   // 0x0062ba98
            CParamRGB* elem = &Shading.Pages[i >> Shading.PageShift][i & Shading.PageMask];
            elem->WriteToXMLSOM(p);   // vtable slot 5
        }
    }

    // Specular (second loop over Specular) -- state 5; dtor = the deep merge
    {
        DeepMergeGuard g(this, &p);
        char first = 1;
        for (i = 0; i < Specular.Count; i++) {
            if (first) { first = 0; p.CursorNewChild(); }   // 0x0058b550
            else { p.CursorNewSibling(); }   // 0x0058b780
            registerItem(&p, "Specular");   // 0x0062ba8c
            CParamRGB* elem = &Specular.Pages[i >> Specular.PageShift][i & Specular.PageMask];
            elem->WriteToXMLSOM(p);   // vtable slot 5
        }
    }
    return 1;
}

#pragma optimize("", on)   // the template members instantiated at the end of the file (ArrayClass2<CXMLSOMAttribute / CXMLSOMNodePtr> dtor / Reset) take the default state, as 0x00402460 / 0x0040246a / 0x00402465 / 0x004024a4
