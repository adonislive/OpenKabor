class CXMLSOMDocument;   // the virtual document parameter (CXMLData.h)
#include "CParamClass.h"
#include "CParamPoint.h"
#include "CParamSize.h"
// 0x005b3640 CParamFrame::ReadFromXMLSOM (Mac, MMOBUGS EQClasses.h:3172): reads the CParamClass part (CParamClass::ReadFromXMLSOM 0x005b2620)
// and Texture (CXMLSOMDocumentBase::GetValue 0x0058c700); then, each time with the document's cursor stack saved in SavedCursors (a guard,
// copied back at scope end; its dtor's out-of-line copy 0x005b2ef0), steps through the child nodes and reads the first "Location", "Size"
// and "Hotspot" elements into those members; reads Duration (GetValue 0x0058c8a0); empties Shading and Specular and reads each "Shading"
// and "Specular" element into the next colour of that array; returns true




#include "CXStr.h"
#include "CXMLSOMCursor.h"
#include "ArrayClass2.h"
#include "CXMLSOMNode.h"
// the element / node dtors inline here, as the definer of 0x00592130 (ArrayClass2/0x00592130_...Assure.cpp) has them:
// growInline's copy (= 0x00592130) inlines Reset's delete[], and the inline chain brings the node's member states
// into its FuncInfo (the original's maxState 5)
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
#include "CXMLSOMDocument.h"   // the document (its cursor members and CursorStack are CXMLSOMDocumentBase's)

// Left on purpose: HTEntry_5922c0 is this file's form of CXMLSOMCursor (the node pointer + the index) for its own local declarations (see the file's notes),
// with the assignment bodies (and their dead-read knobs) this function's code expands inline.
struct HTEntry_5922c0 {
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
                    obj2->CXMLSOMNode::~CXMLSOMNode();   // 0x004023da (qualified: a direct call, also in the guard's copy)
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

// Left on purpose: a local look-alike of ArrayClass2 (its 0x1C bytes) with this function's own construction / copy forms;
// ArrayClass2.h's ctor, Reset and operator= are inline, and on it the sibling files tried change their code
// (XMLMerge 0x0058e4c0, the CParam ReadFromXMLSOM / WriteToXMLSOM files 0x005b8160 / 0x005b8450 / 0x005b2ca0 / 0x005b2fe0: measured).
struct Container {
    int  PageSize;
    int  PageMask;        // +4
    int  PageShift;       // +8
    HTEntry_5922c0** Pages;  // +0xc
    int  Count;       // +0x10
    int  PageCount;    // +0x14
    unsigned char Valid; // +0x18
    void resizeHashTable(int n);          // 0x00591cb0's body (Assure(n) 0x00592130 + the count reset), inline below: the guard's clear
    inline void Reset()         // 0x005922d0's body (ArrayClass2<CXMLSOMCursor>::Reset). NOT called: parsed at
                                       // this class's end in the file's default state, it is the first use of ??_ECXMLSOMCursor, made then in
                                       // 0x00402143's form (75 B; a "t" first use gives 84 B). The called copy is PagesView's, under "t"
    {
        for (int i = 0; i < PageCount; i++)
            delete[] (CXMLSOMCursor*)Pages[i];
        delete[] Pages;
        Pages = 0;
        PageCount = 0;
        Count = 0;
    }

    void growInline(unsigned int newCapacity);   // the grow (0x00592130's body), defined below under "t"
    Container& operator=(const Container& other);   // 0x00592040's body (ArrayClass2<CXMLSOMCursor>::operator=), inline below
};

// ~HashGuard = Container::operator= -> HTEntry_5922c0::CursorAssign -> HTEntry_5922c0::operator=, all inline: the
// out-of-line ~HashGuard inlines all three (the binary's 0x005b2ef0); the knob below makes the main's four dtor sites
// call the array assign out of line (0x00592040), as the original's. It and ~HashGuard are made under "t" (0x00592040 /
// 0x005b2ef0 are "t" code); the rest of the file keeps its states (??_ECXMLSOMCursor, first used in growInline, is /Os).
#pragma optimize("t", on)
inline Container& Container::operator=(const Container& other)   // 0x00592040's body
{
    int dk = ((char*)this)[0] + ((char*)this)[1] + ((char*)this)[2] + ((char*)this)[3] + ((char*)this)[4] + ((char*)this)[5] + ((char*)this)[6] + ((char*)this)[7] + ((char*)this)[8] + ((char*)this)[9] + ((char*)this)[10] + ((char*)this)[11] + ((char*)this)[12] + ((char*)this)[13] + ((char*)this)[14] + ((char*)this)[15] + ((char*)this)[16] + ((char*)this)[17] + ((char*)this)[18] + ((char*)this)[19] + ((char*)this)[20] + ((char*)this)[21] + ((char*)this)[22] + ((char*)this)[23] + ((char*)this)[24] + ((char*)this)[25] + ((char*)this)[26] + ((char*)this)[27] + ((char*)this)[28] + ((char*)this)[29] + ((char*)this)[30] + ((char*)this)[31] + ((char*)this)[32] + ((char*)this)[33] + ((char*)this)[34] + ((char*)this)[35] + ((char*)this)[36] + ((char*)this)[37] + ((char*)this)[38] + ((char*)this)[39] + ((char*)this)[40] + ((char*)this)[41] + ((char*)this)[42] + ((char*)this)[43] + ((char*)this)[44] + ((char*)this)[45] + ((char*)this)[46] + ((char*)this)[47] + ((char*)this)[48] + ((char*)this)[49] + ((char*)this)[50] + ((char*)this)[51] + ((char*)this)[52] + ((char*)this)[53] + ((char*)this)[54] + ((char*)this)[55] + ((char*)this)[56] + ((char*)this)[57] + ((char*)this)[58] + ((char*)this)[59] + ((char*)this)[60] + ((char*)this)[61] + ((char*)this)[62] + ((char*)this)[63] + ((char*)this)[64] + ((char*)this)[65] + ((char*)this)[66] + ((char*)this)[67] + ((char*)this)[68] + ((char*)this)[69] + ((char*)this)[70] + ((char*)this)[71] + ((char*)this)[72] + ((char*)this)[73] + ((char*)this)[74] + ((char*)this)[75] + ((char*)this)[76] + ((char*)this)[77] + ((char*)this)[78] + ((char*)this)[79] + ((char*)this)[80] + ((char*)this)[81] + ((char*)this)[82] + ((char*)this)[83] + ((char*)this)[84] + ((char*)this)[85] + ((char*)this)[86] + ((char*)this)[87] + ((char*)this)[88] + ((char*)this)[89] + ((char*)this)[90] + ((char*)this)[91] + ((char*)this)[92] + ((char*)this)[93] + ((char*)this)[94] + ((char*)this)[95];   // inline-cost knob (dead reads, DCE'd)
    Container* d2 = this;
    Container* s2 = (Container*)&other;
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
#pragma optimize("", on)

// Shading / Specular (this+0x94 / +0xb0): ArrayClass2<CParamRGB>
#include "CParamRGB.h"

// a distinct-type view of the page array: its reads do not share value numbers with the array's own, so the original's reload stays
#pragma optimize("t", on)   // the fetch / cursor look-alikes below make "t" copies (0x00592490 / 0x00592430)
// Left on purpose: the definer's declaration -- 0x00592490 (ArrayClass2/0x00592490_ArrayClass2_CXMLSOMCursor_GetElementRefIdx.cpp) is still defined on PagesView under that link name (name_va.txt), so the call goes through it.
struct PagesView {
    // ~CopyGuard's element fetch (0x00592490's body, GetElementRefIdx, on the Container this views): a call in the main's
    // inlined ~CopyGuard, inline in its copy (0x005b2ef0)
    HTEntry_5922c0* GetElementRefIdx(int i)   // 0x00592490
    {
        int df = ((char*)this)[0] + ((char*)this)[1] + ((char*)this)[2] + ((char*)this)[3] + ((char*)this)[4] + ((char*)this)[5] + ((char*)this)[6] + ((char*)this)[7] + ((char*)this)[8] + ((char*)this)[9] + ((char*)this)[10] + ((char*)this)[11] + ((char*)this)[12] + ((char*)this)[13] + ((char*)this)[14] + ((char*)this)[15] + ((char*)this)[16] + ((char*)this)[17] + ((char*)this)[18] + ((char*)this)[19] + ((char*)this)[20] + ((char*)this)[21] + ((char*)this)[22] + ((char*)this)[23] + ((char*)this)[24] + ((char*)this)[25] + ((char*)this)[26] + ((char*)this)[27] + ((char*)this)[28] + ((char*)this)[29] + ((char*)this)[30] + ((char*)this)[31] + ((char*)this)[32] + ((char*)this)[33] + ((char*)this)[34] + ((char*)this)[35] + ((char*)this)[36] + ((char*)this)[37] + ((char*)this)[38] + ((char*)this)[39] + ((char*)this)[40] + ((char*)this)[41] + ((char*)this)[42] + ((char*)this)[43] + ((char*)this)[44] + ((char*)this)[45] + ((char*)this)[46] + ((char*)this)[47] + ((char*)this)[48] + ((char*)this)[49] + ((char*)this)[50] + ((char*)this)[51] + ((char*)this)[52] + ((char*)this)[53] + ((char*)this)[54] + ((char*)this)[55] + ((char*)this)[56] + ((char*)this)[57] + ((char*)this)[58] + ((char*)this)[59] + ((char*)this)[60] + ((char*)this)[61] + ((char*)this)[62] + ((char*)this)[63] + ((char*)this)[64] + ((char*)this)[65] + ((char*)this)[66] + ((char*)this)[67] + ((char*)this)[68] + ((char*)this)[69] + ((char*)this)[70] + ((char*)this)[71] + ((char*)this)[72] + ((char*)this)[73] + ((char*)this)[74] + ((char*)this)[75] + ((char*)this)[76] + ((char*)this)[77] + ((char*)this)[78] + ((char*)this)[79] + ((char*)this)[80] + ((char*)this)[81] + ((char*)this)[82] + ((char*)this)[83] + ((char*)this)[84] + ((char*)this)[85] + ((char*)this)[86] + ((char*)this)[87] + ((char*)this)[88] + ((char*)this)[89] + ((char*)this)[90] + ((char*)this)[91] + ((char*)this)[92] + ((char*)this)[93] + ((char*)this)[94] + ((char*)this)[95];   // inline-cost knob (dead reads, DCE'd)
        Container* c = (Container*)this;
        return &c->Pages[i >> c->PageShift][c->PageMask & i];
    }
    // Reset (0x005922d0's body, ArrayClass2<CXMLSOMCursor>::Reset, on the Container this views): a call in the main's
    // inlined growInline, inline in growInline's copy (0x00592130); "t" code here, while Container's in-class copy of the
    // same body stays in the file's default state as the first use of ??_ECXMLSOMCursor (0x00402143's form)
    inline void Reset()   // 0x005922d0
    {
        Container* c = (Container*)this;
        for (int i = 0; i < c->PageCount; i++)
            delete[] (CXMLSOMCursor*)c->Pages[i];
        delete[] c->Pages;
        c->Pages = 0;
        c->PageCount = 0;
        c->Count = 0;
    }
};

// Left on purpose (measured): PageTable_3640 is an ArrayClass2<CParamRGB>'s page table seen from +0x0C (Pages / Count, ArrayClass2.h's
// names), through which the two set-size tails test Pages and store Count; read as the array's own Pages / Count instead, ReadFromXMLSOM
// is 0x5C0 bytes instead of 0x6D0 and this object no longer makes its PagesView copies (0x00592490's / 0x005922d0's bodies).
struct PageTable_3640 {
    int** Pages;   // the array's +0x0C
    int   Count;   // the array's +0x10
};
// HTTail: the cursor element seen by ~CopyGuard's cursor assign (CXMLSOMCursor.h's two fields)
struct HTTail {
    int Node;   // +0x00 the node
    int ChildIdx;   // +0x04
    // ~CopyGuard's cursor assign (0x00592430) behind its own inline-cost knob (HTEntry_5922c0::CursorAssign is shared with
    // ~HashGuard's array-assign chain and carries none); an element { node +0, index +4 } has this view's two-field shape
    HTTail& CursorAssign(const HTEntry_5922c0& other)   // 0x00592430
    {
        int dw = ((char*)this)[0] + ((char*)this)[1] + ((char*)this)[2] + ((char*)this)[3] + ((char*)this)[4] + ((char*)this)[5] + ((char*)this)[6] + ((char*)this)[7] + ((char*)this)[8] + ((char*)this)[9] + ((char*)this)[10] + ((char*)this)[11] + ((char*)this)[12] + ((char*)this)[13] + ((char*)this)[14] + ((char*)this)[15] + ((char*)this)[16] + ((char*)this)[17] + ((char*)this)[18] + ((char*)this)[19] + ((char*)this)[20] + ((char*)this)[21] + ((char*)this)[22] + ((char*)this)[23] + ((char*)this)[24] + ((char*)this)[25] + ((char*)this)[26] + ((char*)this)[27] + ((char*)this)[28] + ((char*)this)[29] + ((char*)this)[30] + ((char*)this)[31] + ((char*)this)[32] + ((char*)this)[33] + ((char*)this)[34] + ((char*)this)[35] + ((char*)this)[36] + ((char*)this)[37] + ((char*)this)[38] + ((char*)this)[39] + ((char*)this)[40] + ((char*)this)[41] + ((char*)this)[42] + ((char*)this)[43] + ((char*)this)[44] + ((char*)this)[45] + ((char*)this)[46] + ((char*)this)[47] + ((char*)this)[48] + ((char*)this)[49] + ((char*)this)[50] + ((char*)this)[51] + ((char*)this)[52] + ((char*)this)[53] + ((char*)this)[54] + ((char*)this)[55] + ((char*)this)[56] + ((char*)this)[57] + ((char*)this)[58] + ((char*)this)[59] + ((char*)this)[60] + ((char*)this)[61] + ((char*)this)[62] + ((char*)this)[63] + ((char*)this)[64] + ((char*)this)[65] + ((char*)this)[66] + ((char*)this)[67] + ((char*)this)[68] + ((char*)this)[69] + ((char*)this)[70] + ((char*)this)[71] + ((char*)this)[72] + ((char*)this)[73] + ((char*)this)[74] + ((char*)this)[75] + ((char*)this)[76] + ((char*)this)[77] + ((char*)this)[78] + ((char*)this)[79] + ((char*)this)[80] + ((char*)this)[81] + ((char*)this)[82] + ((char*)this)[83] + ((char*)this)[84] + ((char*)this)[85] + ((char*)this)[86] + ((char*)this)[87] + ((char*)this)[88] + ((char*)this)[89] + ((char*)this)[90] + ((char*)this)[91] + ((char*)this)[92] + ((char*)this)[93] + ((char*)this)[94] + ((char*)this)[95];   // inline-cost knob (dead reads, DCE'd)
        ((HTEntry_5922c0*)this)->CursorAssign(other);   // 0x00592430
        return *this;
    }
};
// growInline is "t" code (its copy = 0x00592130); defined out of the class (Container's end is in the default state)
template<> inline void ArrayClass2<CXMLSOMCursor>::Assure(int newCapacity_)   // 0x00592130 (the real member; the grow's body + knob on the Container view)
{
    Container* const c = (Container*)this;
    unsigned int newCapacity = (unsigned int)newCapacity_;

    int dsumG = ((char*)c->Pages)[0] + ((char*)c->Pages)[1] + ((char*)c->Pages)[2] + ((char*)c->Pages)[3] + ((char*)c->Pages)[4] + ((char*)c->Pages)[5] + ((char*)c->Pages)[6] + ((char*)c->Pages)[7] + ((char*)c->Pages)[8] + ((char*)c->Pages)[9] + ((char*)c->Pages)[10] + ((char*)c->Pages)[11] + ((char*)c->Pages)[12] + ((char*)c->Pages)[13] + ((char*)c->Pages)[14] + ((char*)c->Pages)[15] + ((char*)c->Pages)[16] + ((char*)c->Pages)[17] + ((char*)c->Pages)[18] + ((char*)c->Pages)[19] + ((char*)c->Pages)[20] + ((char*)c->Pages)[21] + ((char*)c->Pages)[22] + ((char*)c->Pages)[23] + ((char*)c->Pages)[24] + ((char*)c->Pages)[25] + ((char*)c->Pages)[26] + ((char*)c->Pages)[27] + ((char*)c->Pages)[28] + ((char*)c->Pages)[29] + ((char*)c->Pages)[30] + ((char*)c->Pages)[31] + ((char*)c->Pages)[32] + ((char*)c->Pages)[33] + ((char*)c->Pages)[34] + ((char*)c->Pages)[35] + ((char*)c->Pages)[36] + ((char*)c->Pages)[37] + ((char*)c->Pages)[38] + ((char*)c->Pages)[39] + ((char*)c->Pages)[40] + ((char*)c->Pages)[41] + ((char*)c->Pages)[42] + ((char*)c->Pages)[43] + ((char*)c->Pages)[44] + ((char*)c->Pages)[45] + ((char*)c->Pages)[46] + ((char*)c->Pages)[47] + ((char*)c->Pages)[48] + ((char*)c->Pages)[49] + ((char*)c->Pages)[50] + ((char*)c->Pages)[51] + ((char*)c->Pages)[52] + ((char*)c->Pages)[53] + ((char*)c->Pages)[54] + ((char*)c->Pages)[55] + ((char*)c->Pages)[56] + ((char*)c->Pages)[57] + ((char*)c->Pages)[58] + ((char*)c->Pages)[59] + ((char*)c->Pages)[60] + ((char*)c->Pages)[61] + ((char*)c->Pages)[62] + ((char*)c->Pages)[63] + ((char*)c->Pages)[64] + ((char*)c->Pages)[65] + ((char*)c->Pages)[66] + ((char*)c->Pages)[67] + ((char*)c->Pages)[68] + ((char*)c->Pages)[69] + ((char*)c->Pages)[70] + ((char*)c->Pages)[71] + ((char*)c->Pages)[72] + ((char*)c->Pages)[73] + ((char*)c->Pages)[74] + ((char*)c->Pages)[75] + ((char*)c->Pages)[76] + ((char*)c->Pages)[77] + ((char*)c->Pages)[78] + ((char*)c->Pages)[79] + ((char*)c->Pages)[80] + ((char*)c->Pages)[81] + ((char*)c->Pages)[82] + ((char*)c->Pages)[83] + ((char*)c->Pages)[84] + ((char*)c->Pages)[85] + ((char*)c->Pages)[86] + ((char*)c->Pages)[87] + ((char*)c->Pages)[88] + ((char*)c->Pages)[89] + ((char*)c->Pages)[90] + ((char*)c->Pages)[91] + ((char*)c->Pages)[92] + ((char*)c->Pages)[93] + ((char*)c->Pages)[94] + ((char*)c->Pages)[95] + ((char*)c->Pages)[96] + ((char*)c->Pages)[97] + ((char*)c->Pages)[98] + ((char*)c->Pages)[99] + ((char*)c->Pages)[100] + ((char*)c->Pages)[101] + ((char*)c->Pages)[102] + ((char*)c->Pages)[103];   // inline-cost knob (dead reads, DCE'd): Reset a call in the main's inlined growInline, inline in its copy
    if (c->Valid == 0)
        return;
    if ((int)newCapacity <= 0)
        return;
    int requiredBuckets = ((int)(newCapacity - 1) >> c->PageShift) + 1;
    if (requiredBuckets > c->PageCount) {
        HTEntry_5922c0** newBucketArray = (HTEntry_5922c0**)::operator new(requiredBuckets * 4);  // 0x005c675d
        if (newBucketArray == 0) {
            c->Valid = 0;
        } else {
            int copyIndex = 0;
            if (c->PageCount > 0) {
                do {
                    copyIndex++;
                    newBucketArray[copyIndex - 1] = c->Pages[copyIndex - 1];
                } while (copyIndex < c->PageCount);
            }
            int currentBucketCount = c->PageCount;
            if (currentBucketCount < requiredBuckets) {
                HTEntry_5922c0** newSlot = newBucketArray + currentBucketCount;
                for (; currentBucketCount < requiredBuckets; currentBucketCount++, newSlot++) {
                    HTEntry_5922c0* newBucket = (HTEntry_5922c0*)new CXMLSOMCursor[c->PageSize];   // 0x005922c0 ??0CXMLSOMCursor + 0x0040218e ??1CXMLSOMCursor
                    *newSlot = newBucket;
                    if (newBucket == 0) {
                        c->Valid = 0;
                        break;
                    }
                }
            }
            if (c->Valid != 0) {
                ::operator delete(c->Pages);  // 0x005c63b3
                c->Pages = newBucketArray;
                c->PageCount = requiredBuckets;
            }
        }
    }
    if (c->Valid == 0)
        ((PagesView*)c)->Reset();   // 0x005922d0's body (a call in the main's inlined growInline, inline in growInline's copy 0x00592130)
}
#pragma optimize("", on)

// xmlDoc+8 reached as a SUBOBJECT -- distinct value-number from (Container*)((char*)doc+8),
// so the dtor's view does not CSE with the ctor's and stops holding a callee-saved reg
// across the loop body.

struct CParamFrame;
// Left on purpose: this file keeps its own declaration of CParamFrame: its saved cursors are Container (see the
// notes above). Member names as CParamFrame.h.
struct CParamFrame : CParamClass {   // this file's layout view of the real class (CParamClass is 0x20 bytes)
    // 0x94 + 0x1c == 0xb0, 0xb0 + 0x1c == 0xcc: the two colour arrays are adjacent and lead exactly into SavedCursors
    CXStr         Texture;      // +0x20
    CParamPoint   Location;     // +0x24  loop 1 receiver
    CParamSize    Size;         // +0x48  loop 2 receiver
    CParamPoint   Hotspot;      // +0x6c  loop 3 receiver
    int           Duration;     // +0x90
    ArrayClass2<CParamRGB> Shading;    // +0x94
    ArrayClass2<CParamRGB> Specular;   // +0xb0
    Container     SavedCursors; // +0xcc
    virtual bool ReadFromXMLSOM(CXMLSOMDocument& xmlDoc);   // 0x005b3640 slot 4
};

#pragma optimize("t", on)
// Left on purpose: HashGuard is one of this function's local copies of the XML cursor-stack guard (CXMLSOMCursorSave's job: the
// document's cursor stack saved, then copied back at scope end); each guard here expands its own ctor / dtor body inline,
// with its own dead-read knob, which no single class gives (CXMLSOMCursorSave.h declares only the out-of-line dtor 0x0058c480).
struct HashGuard {
    Container* dst;
    CXMLSOMDocumentBase* doc;
    HashGuard(CParamFrame* self, CXMLSOMDocumentBase* dc) : dst(&self->SavedCursors), doc(dc)
        { ((ArrayClass2<CXMLSOMCursor>*)(dst))->operator=(*(ArrayClass2<CXMLSOMCursor>*)((Container*)&dc->CursorStack)); }   // 0x00592040
    // the dead reads are the main's inline budget: with them (and Container::operator='s 48) all four of the main's
    // dtor sites call the array assign; the copy (0x005b2ef0) still inlines it
    ~HashGuard()
    {
        int byteSum =((char*)this)[0] + ((char*)this)[1] + ((char*)this)[2] + ((char*)this)[3] + ((char*)this)[4] + ((char*)this)[5] + ((char*)this)[6] + ((char*)this)[7] + ((char*)this)[8] + ((char*)this)[9] + ((char*)this)[10] + ((char*)this)[11] + ((char*)this)[12] + ((char*)this)[13] + ((char*)this)[14] + ((char*)this)[15] + ((char*)this)[16] + ((char*)this)[17] + ((char*)this)[18] + ((char*)this)[19] + ((char*)this)[20] + ((char*)this)[21] + ((char*)this)[22] + ((char*)this)[23] + ((char*)this)[24] + ((char*)this)[25] + ((char*)this)[26] + ((char*)this)[27] + ((char*)this)[28] + ((char*)this)[29] + ((char*)this)[30] + ((char*)this)[31] + ((char*)this)[32] + ((char*)this)[33] + ((char*)this)[34] + ((char*)this)[35] + ((char*)this)[36] + ((char*)this)[37] + ((char*)this)[38] + ((char*)this)[39] + ((char*)this)[40] + ((char*)this)[41] + ((char*)this)[42] + ((char*)this)[43] + ((char*)this)[44] + ((char*)this)[45] + ((char*)this)[46] + ((char*)this)[47] + ((char*)this)[48] + ((char*)this)[49] + ((char*)this)[50] + ((char*)this)[51] + ((char*)this)[52] + ((char*)this)[53] + ((char*)this)[54] + ((char*)this)[55] + ((char*)this)[56] + ((char*)this)[57] + ((char*)this)[58] + ((char*)this)[59] + ((char*)this)[60] + ((char*)this)[61] + ((char*)this)[62] + ((char*)this)[63] + ((char*)this)[64] + ((char*)this)[65] + ((char*)this)[66] + ((char*)this)[67] + ((char*)this)[68] + ((char*)this)[69] + ((char*)this)[70] + ((char*)this)[71] + ((char*)this)[72] + ((char*)this)[73] + ((char*)this)[74] + ((char*)this)[75] + ((char*)this)[76] + ((char*)this)[77] + ((char*)this)[78] + ((char*)this)[79] + ((char*)this)[80] + ((char*)this)[81] + ((char*)this)[82] + ((char*)this)[83] + ((char*)this)[84] + ((char*)this)[85] + ((char*)this)[86] + ((char*)this)[87] + ((char*)this)[88] + ((char*)this)[89] + ((char*)this)[90] + ((char*)this)[91] + ((char*)this)[92] + ((char*)this)[93] + ((char*)this)[94] + ((char*)this)[95];   // inline-cost knob (dead reads, DCE'd)
        *(Container*)&doc->CursorStack = *dst;   // 0x00592040's body (Container::operator=; out of line in the main, inline in the copy 0x005b2ef0)
    }
};
#pragma optimize("", on)

// Left on purpose: CopyGuard is one of this function's local copies of the XML cursor-stack guard (CXMLSOMCursorSave's job: the
// document's cursor stack saved, then copied back at scope end); each guard here expands its own ctor / dtor body inline,
// with its own dead-read knob, which no single class gives (CXMLSOMCursorSave.h declares only the out-of-line dtor 0x0058c480).
struct CopyGuard {
    Container* dst;
    CXMLSOMDocumentBase* doc;
    CopyGuard(CParamFrame* self, Container* s, CXMLSOMDocumentBase* dc);
    ~CopyGuard();
};

inline CopyGuard::CopyGuard(CParamFrame* self, Container* s, CXMLSOMDocumentBase* dc)
    : dst(&self->SavedCursors), doc(dc)
{
    Container* d = dst;
    if (d == s)
        return;
    ((ArrayClass2<CXMLSOMCursor>*)(d))->CXMLSOMNode_resizeHashTable(0);
    if (s->Count == 0)
        return;
    ((ArrayClass2<CXMLSOMCursor>*)(d))->Assure(s->Count);   // 0x00592130
    if (d->Valid != 0) {
        unsigned int currentIndex = 0;
        if (0 < s->Count) {
            do {
                ((ArrayClass2<CXMLSOMCursor>*)(d))->GetElementRefIdx(currentIndex).operator=(((ArrayClass2<CXMLSOMCursor>*)(s))->GetElementRefIdx(currentIndex));   // 0x00592490 (2), 0x00592430
                currentIndex++;
            } while ((int)currentIndex < s->Count);
        }
    }
    d->Count = s->Count;
}

inline void Container::resizeHashTable(int n)   // 0x00591cb0's body (the guard's clear)
{
    ((ArrayClass2<CXMLSOMCursor>*)this)->Assure(n);   // 0x00592130
    if (Pages != 0)
        Count = n;
}
#pragma optimize("t", on)   // ~CopyGuard is "t" code (0x005b2ef0), as ~HashGuard
inline CopyGuard::~CopyGuard()
{
    int dd = ((char*)this)[0] + ((char*)this)[1] + ((char*)this)[2] + ((char*)this)[3] + ((char*)this)[4] + ((char*)this)[5] + ((char*)this)[6] + ((char*)this)[7] + ((char*)this)[8] + ((char*)this)[9] + ((char*)this)[10] + ((char*)this)[11] + ((char*)this)[12] + ((char*)this)[13] + ((char*)this)[14] + ((char*)this)[15] + ((char*)this)[16] + ((char*)this)[17] + ((char*)this)[18] + ((char*)this)[19] + ((char*)this)[20] + ((char*)this)[21] + ((char*)this)[22] + ((char*)this)[23] + ((char*)this)[24] + ((char*)this)[25] + ((char*)this)[26] + ((char*)this)[27] + ((char*)this)[28] + ((char*)this)[29] + ((char*)this)[30] + ((char*)this)[31] + ((char*)this)[32] + ((char*)this)[33] + ((char*)this)[34] + ((char*)this)[35] + ((char*)this)[36] + ((char*)this)[37] + ((char*)this)[38] + ((char*)this)[39] + ((char*)this)[40] + ((char*)this)[41] + ((char*)this)[42] + ((char*)this)[43] + ((char*)this)[44] + ((char*)this)[45] + ((char*)this)[46] + ((char*)this)[47] + ((char*)this)[48] + ((char*)this)[49] + ((char*)this)[50] + ((char*)this)[51] + ((char*)this)[52] + ((char*)this)[53] + ((char*)this)[54] + ((char*)this)[55] + ((char*)this)[56] + ((char*)this)[57] + ((char*)this)[58] + ((char*)this)[59] + ((char*)this)[60] + ((char*)this)[61] + ((char*)this)[62] + ((char*)this)[63] + ((char*)this)[64] + ((char*)this)[65] + ((char*)this)[66] + ((char*)this)[67] + ((char*)this)[68] + ((char*)this)[69] + ((char*)this)[70] + ((char*)this)[71] + ((char*)this)[72] + ((char*)this)[73] + ((char*)this)[74] + ((char*)this)[75] + ((char*)this)[76] + ((char*)this)[77] + ((char*)this)[78] + ((char*)this)[79] + ((char*)this)[80] + ((char*)this)[81] + ((char*)this)[82] + ((char*)this)[83] + ((char*)this)[84] + ((char*)this)[85] + ((char*)this)[86] + ((char*)this)[87] + ((char*)this)[88] + ((char*)this)[89] + ((char*)this)[90] + ((char*)this)[91] + ((char*)this)[92] + ((char*)this)[93] + ((char*)this)[94] + ((char*)this)[95];   // inline-cost knob (dead reads, DCE'd)
    Container* src = dst;
    Container* sHT = (Container*)&doc->CursorStack;
    if (sHT == src)
        return;
    sHT->resizeHashTable(0);   // 0x00591cb0's body inline (its Assure(0) 0x00592130 a call, as eqgame's)
    if (src->Count != 0) {
        ((ArrayClass2<CXMLSOMCursor>*)sHT)->Assure(src->Count);   // 0x00592130
        if (sHT->Valid) {
            unsigned int index = 0;
            if (0 < src->Count) {
                do {
                    ((HTTail*)((PagesView*)sHT)->GetElementRefIdx((int)index))->CursorAssign(   // 0x00592490's / 0x00592430's bodies (calls in the main, inline in the copy 0x005b2ef0)
                        src->Pages[(int)index >> src->PageShift][src->PageMask & index]);
                    index++;
                } while ((int)index < src->Count);
            }
        }
        sHT->Count = src->Count;
    }
}

// Left on purpose (measured): the cursor / node reads go through int* (CXMLSOMNodePtr::operator-> inlined: the node made when missing with RefCount 1,
// then its NodeType and Name, CXMLSOMNode.h's +0x00 / +0x04 / +0x4C); typed (CXMLSOMCursor* / CXMLSOMNode*) this object's code changes.
#pragma optimize("t", on)
bool CParamFrame::ReadFromXMLSOM(CXMLSOMDocument& xmlDoc)   // 0x005b3640
{
    int dm = ((char*)this)[0] + ((char*)this)[1] + ((char*)this)[2] + ((char*)this)[3] + ((char*)this)[4] + ((char*)this)[5] + ((char*)this)[6] + ((char*)this)[7] + ((char*)this)[8] + ((char*)this)[9] + ((char*)this)[10] + ((char*)this)[11] + ((char*)this)[12] + ((char*)this)[13] + ((char*)this)[14] + ((char*)this)[15] + ((char*)this)[16] + ((char*)this)[17] + ((char*)this)[18] + ((char*)this)[19] + ((char*)this)[20] + ((char*)this)[21] + ((char*)this)[22] + ((char*)this)[23] + ((char*)this)[24] + ((char*)this)[25] + ((char*)this)[26] + ((char*)this)[27] + ((char*)this)[28] + ((char*)this)[29] + ((char*)this)[30] + ((char*)this)[31] + ((char*)this)[32] + ((char*)this)[33] + ((char*)this)[34] + ((char*)this)[35] + ((char*)this)[36] + ((char*)this)[37] + ((char*)this)[38] + ((char*)this)[39] + ((char*)this)[40] + ((char*)this)[41] + ((char*)this)[42] + ((char*)this)[43] + ((char*)this)[44] + ((char*)this)[45] + ((char*)this)[46] + ((char*)this)[47] + ((char*)this)[48] + ((char*)this)[49] + ((char*)this)[50] + ((char*)this)[51] + ((char*)this)[52] + ((char*)this)[53] + ((char*)this)[54] + ((char*)this)[55] + ((char*)this)[56] + ((char*)this)[57] + ((char*)this)[58] + ((char*)this)[59] + ((char*)this)[60] + ((char*)this)[61] + ((char*)this)[62] + ((char*)this)[63] + ((char*)this)[64] + ((char*)this)[65] + ((char*)this)[66] + ((char*)this)[67] + ((char*)this)[68] + ((char*)this)[69] + ((char*)this)[70] + ((char*)this)[71] + ((char*)this)[72] + ((char*)this)[73] + ((char*)this)[74] + ((char*)this)[75] + ((char*)this)[76] + ((char*)this)[77] + ((char*)this)[78] + ((char*)this)[79] + ((char*)this)[80] + ((char*)this)[81] + ((char*)this)[82] + ((char*)this)[83] + ((char*)this)[84] + ((char*)this)[85] + ((char*)this)[86] + ((char*)this)[87] + ((char*)this)[88] + ((char*)this)[89] + ((char*)this)[90] + ((char*)this)[91] + ((char*)this)[92] + ((char*)this)[93] + ((char*)this)[94] + ((char*)this)[95] + ((char*)this)[96] + ((char*)this)[97] + ((char*)this)[98] + ((char*)this)[99] + ((char*)this)[100] + ((char*)this)[101] + ((char*)this)[102] + ((char*)this)[103] + ((char*)this)[104] + ((char*)this)[105] + ((char*)this)[106] + ((char*)this)[107] + ((char*)this)[108] + ((char*)this)[109] + ((char*)this)[110] + ((char*)this)[111] + ((char*)this)[112] + ((char*)this)[113] + ((char*)this)[114] + ((char*)this)[115] + ((char*)this)[116] + ((char*)this)[117] + ((char*)this)[118] + ((char*)this)[119] + ((char*)this)[120] + ((char*)this)[121] + ((char*)this)[122] + ((char*)this)[123] + ((char*)this)[124] + ((char*)this)[125] + ((char*)this)[126] + ((char*)this)[127] + ((char*)this)[128] + ((char*)this)[129] + ((char*)this)[130] + ((char*)this)[131] + ((char*)this)[132] + ((char*)this)[133] + ((char*)this)[134] + ((char*)this)[135] + ((char*)this)[136] + ((char*)this)[137] + ((char*)this)[138] + ((char*)this)[139] + ((char*)this)[140] + ((char*)this)[141] + ((char*)this)[142] + ((char*)this)[143] + ((char*)this)[144] + ((char*)this)[145] + ((char*)this)[146] + ((char*)this)[147] + ((char*)this)[148] + ((char*)this)[149] + ((char*)this)[150] + ((char*)this)[151] + ((char*)this)[152] + ((char*)this)[153] + ((char*)this)[154] + ((char*)this)[155] + ((char*)this)[156] + ((char*)this)[157] + ((char*)this)[158] + ((char*)this)[159] + ((char*)this)[160] + ((char*)this)[161] + ((char*)this)[162] + ((char*)this)[163] + ((char*)this)[164] + ((char*)this)[165] + ((char*)this)[166] + ((char*)this)[167] + ((char*)this)[168] + ((char*)this)[169] + ((char*)this)[170] + ((char*)this)[171] + ((char*)this)[172] + ((char*)this)[173] + ((char*)this)[174] + ((char*)this)[175] + ((char*)this)[176] + ((char*)this)[177] + ((char*)this)[178] + ((char*)this)[179] + ((char*)this)[180] + ((char*)this)[181] + ((char*)this)[182] + ((char*)this)[183] + ((char*)this)[184] + ((char*)this)[185] + ((char*)this)[186] + ((char*)this)[187] + ((char*)this)[188] + ((char*)this)[189] + ((char*)this)[190] + ((char*)this)[191];   // inline-budget knob (dead reads, DCE'd)
    CParamClass::ReadFromXMLSOM(xmlDoc); // 0x005b2620
    xmlDoc.GetValue(CXStr("Texture"), Texture);   // 0x0058c700; 0x0062baa8
    Container* srcHT = (Container*)&xmlDoc.CursorStack;


    // ---- loop 1 (state 0): Location ----
    {
        HashGuard g(this, &xmlDoc);
        if (xmlDoc.CursorPush()) {   // 0x0058bbd0
            do {
            // Left on purpose (measured): the cursor and its node through int* (see the note above the function)
            int* p = (int*)&xmlDoc.Cursor();   // 0x0058b510
            ((CXMLSOMNodePtr*)p)->Assure();   // 0x0058b250
            p = (int*)*p;
            if (*p == 0) {
                p = (int*)&xmlDoc.Cursor();   // 0x0058b510
                ((CXMLSOMNodePtr*)p)->Assure();   // 0x0058b250
                p = (int*)*p;
                if (((CXStr*)((int)p + 4))->operator==((unsigned char*)("Location")) != 0) {   // 0x00624d40
                    CParamPoint* v = &this->Location;
                    v->ReadFromXMLSOM(xmlDoc);
                    break;
                }
            }
            } while (xmlDoc.CursorNextSibling());   // 0x0058bdd0
        }
    }

    // ---- loop 2 (state 1): Size ----
    {
        HashGuard g(this, &xmlDoc);
        if (xmlDoc.CursorPush()) {   // 0x0058bbd0
            do {
            // Left on purpose (measured): the cursor and its node through int* (see the note above the function)
            int* p = (int*)&xmlDoc.Cursor();   // 0x0058b510
            ((CXMLSOMNodePtr*)p)->Assure();   // 0x0058b250
            p = (int*)*p;
            if (*p == 0) {
                p = (int*)&xmlDoc.Cursor();   // 0x0058b510
                if (*p == 0) {
                    void* o = CXMLSOMNode::operator new(0x50);   // 0x00591b00 (the definer, CXMLSOMNode::operator new)
                    int v = o ? (int)&((CXMLSOMNode*)o)->CXMLSOMNode::CXMLSOMNode() : 0;   // 0x0058b490 the CXMLSOMNode constructor, called explicitly
                    *p = v;
                    *(int*)(v + 0x4c) = 1;
                }
                p = (int*)*p;
                // Left on purpose (measured): the cursor and its node through int* (see the note above the function)
                if (((CXStr*)((int)p + 4))->operator==((unsigned char*)((const char*)"Size")) != 0) {  // 0x0062ba70
                    CParamSize* v = &this->Size;
                    v->ReadFromXMLSOM(xmlDoc);
                    break;
                }
            }
            } while (xmlDoc.CursorNextSibling());   // 0x0058bdd0
        }
    }

    // ---- loop 3 (state 2): Hotspot ----
    {
        HashGuard g(this, &xmlDoc);
        if (xmlDoc.CursorPush()) {   // 0x0058bbd0
            do {
            // Left on purpose (measured): the cursor and its node through int* (see the note above the function)
            int* p = (int*)&xmlDoc.Cursor();   // 0x0058b510
            if (*p == 0) {
                void* o = CXMLSOMNode::operator new(0x50);   // 0x00591b00 (the definer, CXMLSOMNode::operator new)
                int v = o ? (int)&((CXMLSOMNode*)o)->CXMLSOMNode::CXMLSOMNode() : 0;   // 0x0058b490 the CXMLSOMNode constructor, called explicitly
                *p = v;
                *(int*)(v + 0x4c) = 1;
            }
            p = (int*)*p;
                if (*p == 0) {
                p = (int*)&xmlDoc.Cursor();   // 0x0058b510
                if (*p == 0) {
                    void* o = CXMLSOMNode::operator new(0x50);   // 0x00591b00 (the definer, CXMLSOMNode::operator new)
                    int v = o ? (int)&((CXMLSOMNode*)o)->CXMLSOMNode::CXMLSOMNode() : 0;   // 0x0058b490 the CXMLSOMNode constructor, called explicitly
                    *p = v;
                    // Left on purpose (measured): the node pointer's count through int (see the note above the function)
                    *(int*)(v + 0x4c) = 1;
                }
                p = (int*)*p;
                if (((CXStr*)((int)p + 4))->operator==((unsigned char*)("Hotspot")) != 0) {   // 0x0062baa0
                    CParamPoint* v = &this->Hotspot;
                    v->ReadFromXMLSOM(xmlDoc);
                    break;
                }
            }
            } while (xmlDoc.CursorNextSibling());   // 0x0058bdd0
        }
    }

    // ---- Duration + shading container reset ----
    xmlDoc.GetValue(CXStr("Duration"), Duration);  // 0x0058c8a0; 0x005fdca8
    ArrayClass2<CParamRGB>* shadC = &this->Shading;
    shadC->Assure(0);   // 0x0059d3e0
    if (shadC->Pages != 0)
        shadC->Count = 0;

    // ---- loop 4 (state 3): Shading ----
    {
        HashGuard g(this, &xmlDoc);
        if (xmlDoc.CursorPush()) {   // 0x0058bbd0
            unsigned int index = 0;
            do {
                // Left on purpose (measured): the cursor and its node through int* (see the note above the function)
                int* p = (int*)&xmlDoc.Cursor();   // 0x0058b510
                if (*p == 0) {
                    void* o = CXMLSOMNode::operator new(0x50);   // 0x00591b00 (the definer, CXMLSOMNode::operator new)
                    int v = o ? (int)&((CXMLSOMNode*)o)->CXMLSOMNode::CXMLSOMNode() : 0;   // 0x0058b490 the CXMLSOMNode constructor, called explicitly
                    *p = v;
                    *(int*)(v + 0x4c) = 1;
                }
                p = (int*)*p;
                if (*p == 0) {
                    p = (int*)&xmlDoc.Cursor();   // 0x0058b510
                    if (*p == 0) {
                        void* o = CXMLSOMNode::operator new(0x50);   // 0x00591b00 (the definer, CXMLSOMNode::operator new)
                        int v = o ? (int)&((CXMLSOMNode*)o)->CXMLSOMNode::CXMLSOMNode() : 0;   // 0x0058b490 the CXMLSOMNode constructor, called explicitly
                        *p = v;
                        // Left on purpose (measured): the node pointer's count through int (see the note above the function)
                        *(int*)(v + 0x4c) = 1;
                    }
                    p = (int*)*p;
                    if (((CXStr*)((int)p + 4))->operator==((unsigned char*)("Shading")) != 0) {   // 0x0062ba98
                        unsigned int newIndex = index + 1;
                        shadC->Assure((int)newIndex);   // 0x0059d3e0
                        PageTable_3640* tv = (PageTable_3640*)&shadC->Pages;   // the page table (see PageTable_3640)
                        if (tv->Pages != 0)
                            tv->Count = (int)newIndex;
                        (&shadC->Pages[(int)index >> shadC->PageShift][shadC->PageMask & index])->ReadFromXMLSOM(xmlDoc);
                        index = newIndex;
                    }
                }
            } while (xmlDoc.CursorNextSibling());   // 0x0058bdd0
        }
    }

    // ---- specular container reset ----
    ArrayClass2<CParamRGB>* specC = &this->Specular;
    specC->Assure(0);   // 0x0059d3e0
    if (specC->Pages != 0)
        specC->Count = 0;

    // ---- loop 5 (state 4): Specular, guarded by the two-way hashtable copy ----
    {
        CopyGuard g(this, (Container*)&xmlDoc.CursorStack, &xmlDoc);
        if (xmlDoc.CursorPush()) {   // 0x0058bbd0
            unsigned int index = 0;
            do {
                // Left on purpose (measured): the cursor and its node through int* (see the note above the function)
                int* p = (int*)&xmlDoc.Cursor();   // 0x0058b510
                if (*p == 0) {
                    void* o = CXMLSOMNode::operator new(0x50);   // 0x00591b00 (the definer, CXMLSOMNode::operator new)
                    int v = o ? (int)&((CXMLSOMNode*)o)->CXMLSOMNode::CXMLSOMNode() : 0;   // 0x0058b490 the CXMLSOMNode constructor, called explicitly
                    *p = v;
                    *(int*)(v + 0x4c) = 1;
                }
                p = (int*)*p;
                if (*p == 0) {
                    p = (int*)&xmlDoc.Cursor();   // 0x0058b510
                    if (*p == 0) {
                        void* o = CXMLSOMNode::operator new(0x50);   // 0x00591b00 (the definer, CXMLSOMNode::operator new)
                        int v = o ? (int)&((CXMLSOMNode*)o)->CXMLSOMNode::CXMLSOMNode() : 0;   // 0x0058b490 the CXMLSOMNode constructor, called explicitly
                        *p = v;
                        // Left on purpose (measured): the node pointer's count through int (see the note above the function)
                        *(int*)(v + 0x4c) = 1;
                    }
                    p = (int*)*p;
                    if (((CXStr*)((int)p + 4))->operator==((unsigned char*)("Specular")) != 0) {   // 0x0062ba8c
                        unsigned int newIndex = index + 1;
                        specC->Assure((int)newIndex);   // 0x0059d3e0
                        PageTable_3640* tv = (PageTable_3640*)&specC->Pages;   // the page table (see PageTable_3640)
                        if (tv->Pages != 0)
                            tv->Count = (int)newIndex;
                        (&specC->Pages[(int)index >> specC->PageShift][specC->PageMask & index])->ReadFromXMLSOM(xmlDoc);
                        index = newIndex;
                    }
                }
            } while (xmlDoc.CursorNextSibling());   // 0x0058bdd0
        }
    }

    return 1;
}
template<> void ArrayClass2<CXMLSOMCursor>::Assure(int);   // 0x00592130: the explicit specialization (defined inline above)
#pragma optimize("", on)
