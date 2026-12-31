class CXMLSOMDocument;   // the virtual document parameter (CXMLData.h)
#include "CParamUi2DAnimation.h"
#include "CParamClass.h"
// 0x005b45b0 CParamUi2DAnimation::ReadFromXMLSOM (Mac, MMOBUGS EQClasses.h:3613): reads the class from the XML document: CParamClass's
// part (0x005b2620), Cycle, Grid, Vertical, CellWidth, CellHeight (CXMLSOMDocumentBase::GetValue 0x0058c990 / 0x0058c8a0); then, with
// the document's cursor stack saved in SavedCursors, one frame for each "Frames" child (Frames grown by one, the frame read from it);
// the cursor stack copied back; returns true


#include "CXStr.h"
#include "CXMLSOMNodePtr.h"   // the cursor's node
// Left on purpose (measured): this file's own CXMLSOMCursor, CXMLSOMCursor.h's members and names, with the default ctor
// declared out of line (0x005922c0, the implicit-ctor fold) that this file's new CXMLSOMCursor[] calls; with CXMLSOMCursor.h this object's code changes.
class CXMLSOMCursor {
public:
    CXMLSOMCursor();                                        // 0x005922c0 (??0CXMLSOMCursor@@QAE@XZ, the implicit-ctor fold)
    ~CXMLSOMCursor();                                       // 0x0040218e
    CXMLSOMNodePtr Node;                                    // +0x00 the node
    int   ChildIdx;                                         // +0x04 (8 bytes: new CXMLSOMCursor[] steps by 8 as the original)
    CXMLSOMCursor& operator=(const CXMLSOMCursor& other);   // 0x00592430
};
#include "ArrayClass2.h"   // moved up for the container; the real template
// the inlined wrapper (mirrors Hash::clear / 0x00591cb0)
inline void SetLength_2c(ArrayClass2<CParamFrame>* a, int n) {
        (void)sizeof((delete[] (CXMLSOMCursor*)0, 0));   // no code (unevaluated) -- the first delete[] of CXMLSOMCursor, parsed here in the default state, so the compiler-made ??_ECXMLSOMCursor is the binary's 75 B 0x00402143
        a->Assure(n);   // 0x0059d560
        if (*(CParamFrame** volatile*)&a->Pages != 0)
            a->Count = n;
}

#pragma optimize("t", on)


// ArrayClass2<CXMLSOMCursor>::Reset 0x005922d0: ArrayClass2.h's generic body as an explicit specialization, made here under "t"
// (the binary's 98 B; as 0x00598c50), visible to ArrayClass2<CXMLSOMCursor>::Assure below, whose out-of-line copy 0x00592130 inlines it
template<> inline void ArrayClass2<CXMLSOMCursor>::Reset()
{
    for (int i = 0; i < PageCount; i++)
        delete[] Pages[i];   // 0x00402143 ??_ECXMLSOMCursor
    delete[] Pages;
    Pages = 0;
    PageCount = 0;
    Count = 0;
}
// ArrayClass2<CXMLSOMCursor>::Assure 0x00592130 (the real member):
// the same body on ArrayClass2.h's layout (Hash's fields at the same offsets), its dead-read knob kept, made here under "t"
template<> inline void ArrayClass2<CXMLSOMCursor>::Assure(int newCapacity_)   // 0x00592130
{
    unsigned int newCapacity = (unsigned int)newCapacity_;
    int dsumG = ((char*)Pages)[0] + ((char*)Pages)[1] + ((char*)Pages)[2] + ((char*)Pages)[3] + ((char*)Pages)[4] + ((char*)Pages)[5] + ((char*)Pages)[6] + ((char*)Pages)[7] + ((char*)Pages)[8] + ((char*)Pages)[9] + ((char*)Pages)[10] + ((char*)Pages)[11] + ((char*)Pages)[12] + ((char*)Pages)[13] + ((char*)Pages)[14] + ((char*)Pages)[15] + ((char*)Pages)[16] + ((char*)Pages)[17] + ((char*)Pages)[18] + ((char*)Pages)[19] + ((char*)Pages)[20] + ((char*)Pages)[21] + ((char*)Pages)[22] + ((char*)Pages)[23] + ((char*)Pages)[24] + ((char*)Pages)[25] + ((char*)Pages)[26] + ((char*)Pages)[27] + ((char*)Pages)[28] + ((char*)Pages)[29] + ((char*)Pages)[30] + ((char*)Pages)[31] + ((char*)Pages)[32] + ((char*)Pages)[33] + ((char*)Pages)[34] + ((char*)Pages)[35] + ((char*)Pages)[36] + ((char*)Pages)[37] + ((char*)Pages)[38] + ((char*)Pages)[39];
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
        Reset();   // 0x005922d0
}
#include "CXMLSOMNode.h"   // the real class
// Left on purpose (measured): this file's own CXMLSOMDocumentBase, with CXMLSOMDocumentBase.h's first members (names
// and types) and the methods this file calls; the header brings CXMLSOMCursor.h, which clashes with this file's own CXMLSOMCursor
// (measured: see its note).
class CXMLSOMDocumentBase {   // definers' declarations (CXMLSOMDocumentBase.h)
public:
    virtual ~CXMLSOMDocumentBase();                      // 0x0058e0b0 (vtable 0x005eadfc)
    CXMLSOMNodePtr             Root;                     // +0x04
    ArrayClass2<CXMLSOMCursor> CursorStack;              // +0x08
    CXMLSOMCursor& Cursor();   // 0x0058b510
    bool CursorPush();   // 0x0058bbd0
    bool CursorNextSibling();   // 0x0058bdd0
    bool GetValue(CXStr name, int& value);   // 0x0058c8a0
    bool GetValue(CXStr name, bool& value);   // 0x0058c990
};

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
// CXMLSOMCursor::operator= 0x00592430 under its real name, inline here with the view's knob (a call in the main's inlined
// ~HashSwapper, inline in its out-of-line copy 0x005b2ef0); this file's out-of-line
// copy is ??4CXMLSOMCursor@@QAEAAV0@ABV0@@Z (pick-any)
inline CXMLSOMCursor& CXMLSOMCursor::operator=(const CXMLSOMCursor& other)   // 0x00592430
{
    int dw = ((char*)this)[0] + ((char*)this)[1] + ((char*)this)[2] + ((char*)this)[3] + ((char*)this)[4] + ((char*)this)[5] + ((char*)this)[6] + ((char*)this)[7] + ((char*)this)[8] + ((char*)this)[9] + ((char*)this)[10] + ((char*)this)[11] + ((char*)this)[12] + ((char*)this)[13] + ((char*)this)[14] + ((char*)this)[15] + ((char*)this)[16] + ((char*)this)[17] + ((char*)this)[18] + ((char*)this)[19] + ((char*)this)[20] + ((char*)this)[21] + ((char*)this)[22] + ((char*)this)[23] + ((char*)this)[24] + ((char*)this)[25] + ((char*)this)[26] + ((char*)this)[27] + ((char*)this)[28] + ((char*)this)[29] + ((char*)this)[30] + ((char*)this)[31] + ((char*)this)[32] + ((char*)this)[33] + ((char*)this)[34] + ((char*)this)[35] + ((char*)this)[36] + ((char*)this)[37] + ((char*)this)[38] + ((char*)this)[39] + ((char*)this)[40] + ((char*)this)[41] + ((char*)this)[42] + ((char*)this)[43] + ((char*)this)[44] + ((char*)this)[45] + ((char*)this)[46] + ((char*)this)[47] + ((char*)this)[48] + ((char*)this)[49] + ((char*)this)[50] + ((char*)this)[51] + ((char*)this)[52] + ((char*)this)[53] + ((char*)this)[54] + ((char*)this)[55] + ((char*)this)[56] + ((char*)this)[57] + ((char*)this)[58] + ((char*)this)[59] + ((char*)this)[60] + ((char*)this)[61] + ((char*)this)[62] + ((char*)this)[63] + ((char*)this)[64] + ((char*)this)[65] + ((char*)this)[66] + ((char*)this)[67] + ((char*)this)[68] + ((char*)this)[69] + ((char*)this)[70] + ((char*)this)[71] + ((char*)this)[72] + ((char*)this)[73] + ((char*)this)[74] + ((char*)this)[75] + ((char*)this)[76] + ((char*)this)[77] + ((char*)this)[78] + ((char*)this)[79] + ((char*)this)[80] + ((char*)this)[81] + ((char*)this)[82] + ((char*)this)[83] + ((char*)this)[84] + ((char*)this)[85] + ((char*)this)[86] + ((char*)this)[87] + ((char*)this)[88] + ((char*)this)[89] + ((char*)this)[90] + ((char*)this)[91] + ((char*)this)[92] + ((char*)this)[93] + ((char*)this)[94] + ((char*)this)[95];   // inline-cost knob (dead reads, DCE'd), as the view had it
    ((HTEntry_5922c0*)this)->CursorAssign(*(const HTEntry_5922c0*)&other);   // 0x00592430; the node assign + the index
    return *this;
}

// HashTable header (element size 8: HTEntry_5922c0)
// Left on purpose: Hash is part of this CParam function's handling of its class's ArrayClass2<CXMLSOMCursor> member (the saved cursors): it defines an inline look-alike of 0x00592490 under the name name_va.txt lists (?GetElementRefIdx@Hash@@...), whose copy dedefine.txt redirects onto ArrayClass2<CXMLSOMCursor>::GetElementRefIdx. XML family work.
struct Hash {
    int PageSize;        // +0x00
    unsigned int PageMask;    // +0x04
    int PageShift;            // +0x08
    HTEntry_5922c0** Pages;      // +0x0c
    int Count;            // +0x10
    int PageCount;      // +0x14
    char Valid;          // +0x18

    HTEntry_5922c0* GetElementRefIdx(int i)   // 0x00592490's body (GetElementRefIdx): a call in the main's inlined ~HashSwapper, inline in its copy
    {
        int df = ((char*)this)[0] + ((char*)this)[1] + ((char*)this)[2] + ((char*)this)[3] + ((char*)this)[4] + ((char*)this)[5] + ((char*)this)[6] + ((char*)this)[7] + ((char*)this)[8] + ((char*)this)[9] + ((char*)this)[10] + ((char*)this)[11] + ((char*)this)[12] + ((char*)this)[13] + ((char*)this)[14] + ((char*)this)[15] + ((char*)this)[16] + ((char*)this)[17] + ((char*)this)[18] + ((char*)this)[19] + ((char*)this)[20] + ((char*)this)[21] + ((char*)this)[22] + ((char*)this)[23] + ((char*)this)[24] + ((char*)this)[25] + ((char*)this)[26] + ((char*)this)[27] + ((char*)this)[28] + ((char*)this)[29] + ((char*)this)[30] + ((char*)this)[31] + ((char*)this)[32] + ((char*)this)[33] + ((char*)this)[34] + ((char*)this)[35] + ((char*)this)[36] + ((char*)this)[37] + ((char*)this)[38] + ((char*)this)[39] + ((char*)this)[40] + ((char*)this)[41] + ((char*)this)[42] + ((char*)this)[43] + ((char*)this)[44] + ((char*)this)[45] + ((char*)this)[46] + ((char*)this)[47] + ((char*)this)[48] + ((char*)this)[49] + ((char*)this)[50] + ((char*)this)[51] + ((char*)this)[52] + ((char*)this)[53] + ((char*)this)[54] + ((char*)this)[55] + ((char*)this)[56] + ((char*)this)[57] + ((char*)this)[58] + ((char*)this)[59] + ((char*)this)[60] + ((char*)this)[61] + ((char*)this)[62] + ((char*)this)[63] + ((char*)this)[64] + ((char*)this)[65] + ((char*)this)[66] + ((char*)this)[67] + ((char*)this)[68] + ((char*)this)[69] + ((char*)this)[70] + ((char*)this)[71] + ((char*)this)[72] + ((char*)this)[73] + ((char*)this)[74] + ((char*)this)[75] + ((char*)this)[76] + ((char*)this)[77] + ((char*)this)[78] + ((char*)this)[79] + ((char*)this)[80] + ((char*)this)[81] + ((char*)this)[82] + ((char*)this)[83] + ((char*)this)[84] + ((char*)this)[85] + ((char*)this)[86] + ((char*)this)[87] + ((char*)this)[88] + ((char*)this)[89] + ((char*)this)[90] + ((char*)this)[91] + ((char*)this)[92] + ((char*)this)[93] + ((char*)this)[94] + ((char*)this)[95];   // inline-cost knob (dead reads, DCE'd)
        return &Pages[i >> PageShift][PageMask & i];
    }
    void Reset();                            // 0x005922d0 (ArrayClass2<CXMLSOMCursor>::Reset, out of line)

    // inlined wrapper (0x00591cb0): calls out-of-line resize then sets count
    void clear(unsigned int n) {
        ((ArrayClass2<CXMLSOMCursor>*)this)->Assure(n);   // 0x00592130
        if (Pages != 0)
            Count = n;
    }

    // inlined getItem for the source side of the copy loop
    HTEntry_5922c0* getItemInline(int idx) {
        return &Pages[idx >> PageShift][PageMask & idx];
    }

    // (the grow, 0x00592130, is the explicit specialization ArrayClass2<CXMLSOMCursor>::Assure above)
};


// the saved-cursor guard: its ctor copies the document's cursor stack into SavedCursors, its dtor copies it back; its out-of-line
// dtor is 0x005b2ef0
// Left on purpose: HashSwapper is a local helper of this CParam function for its class's ArrayClass2<CXMLSOMCursor> member (the saved cursors), used around 0x00592490; it goes with that function's own conversion (XML family work).
struct HashSwapper {
    Hash*   srcH;   // +0x00
    CXMLSOMDocumentBase* doc;    // +0x04 the document (its CursorStack)
    HashSwapper(Hash* s, CXMLSOMDocumentBase* d) : srcH(s), doc(d)
    {
        ((ArrayClass2<CXMLSOMCursor>*)(srcH))->operator=(*(ArrayClass2<CXMLSOMCursor>*)((Hash*)&d->CursorStack));   // 0x00592040
    }
    __forceinline ~HashSwapper()   // forced inline
    {
        int dd = ((char*)this)[0] + ((char*)this)[1] + ((char*)this)[2] + ((char*)this)[3] + ((char*)this)[4] + ((char*)this)[5] + ((char*)this)[6] + ((char*)this)[7] + ((char*)this)[8] + ((char*)this)[9] + ((char*)this)[10] + ((char*)this)[11] + ((char*)this)[12] + ((char*)this)[13] + ((char*)this)[14] + ((char*)this)[15] + ((char*)this)[16] + ((char*)this)[17] + ((char*)this)[18] + ((char*)this)[19] + ((char*)this)[20] + ((char*)this)[21] + ((char*)this)[22] + ((char*)this)[23] + ((char*)this)[24] + ((char*)this)[25] + ((char*)this)[26] + ((char*)this)[27] + ((char*)this)[28] + ((char*)this)[29] + ((char*)this)[30] + ((char*)this)[31] + ((char*)this)[32] + ((char*)this)[33] + ((char*)this)[34] + ((char*)this)[35] + ((char*)this)[36] + ((char*)this)[37] + ((char*)this)[38] + ((char*)this)[39] + ((char*)this)[40] + ((char*)this)[41] + ((char*)this)[42] + ((char*)this)[43] + ((char*)this)[44] + ((char*)this)[45] + ((char*)this)[46] + ((char*)this)[47] + ((char*)this)[48] + ((char*)this)[49] + ((char*)this)[50] + ((char*)this)[51] + ((char*)this)[52] + ((char*)this)[53] + ((char*)this)[54] + ((char*)this)[55] + ((char*)this)[56] + ((char*)this)[57] + ((char*)this)[58] + ((char*)this)[59] + ((char*)this)[60] + ((char*)this)[61] + ((char*)this)[62] + ((char*)this)[63] + ((char*)this)[64] + ((char*)this)[65] + ((char*)this)[66] + ((char*)this)[67] + ((char*)this)[68] + ((char*)this)[69] + ((char*)this)[70] + ((char*)this)[71] + ((char*)this)[72] + ((char*)this)[73] + ((char*)this)[74] + ((char*)this)[75] + ((char*)this)[76] + ((char*)this)[77] + ((char*)this)[78] + ((char*)this)[79] + ((char*)this)[80] + ((char*)this)[81] + ((char*)this)[82] + ((char*)this)[83] + ((char*)this)[84] + ((char*)this)[85] + ((char*)this)[86] + ((char*)this)[87] + ((char*)this)[88] + ((char*)this)[89] + ((char*)this)[90] + ((char*)this)[91] + ((char*)this)[92] + ((char*)this)[93] + ((char*)this)[94] + ((char*)this)[95] + ((char*)this)[96] + ((char*)this)[97] + ((char*)this)[98] + ((char*)this)[99] + ((char*)this)[100] + ((char*)this)[101] + ((char*)this)[102] + ((char*)this)[103] + ((char*)this)[104] + ((char*)this)[105] + ((char*)this)[106] + ((char*)this)[107] + ((char*)this)[108] + ((char*)this)[109] + ((char*)this)[110] + ((char*)this)[111] + ((char*)this)[112] + ((char*)this)[113] + ((char*)this)[114] + ((char*)this)[115] + ((char*)this)[116] + ((char*)this)[117] + ((char*)this)[118] + ((char*)this)[119] + ((char*)this)[120] + ((char*)this)[121] + ((char*)this)[122] + ((char*)this)[123] + ((char*)this)[124] + ((char*)this)[125] + ((char*)this)[126] + ((char*)this)[127] + ((char*)this)[128] + ((char*)this)[129] + ((char*)this)[130] + ((char*)this)[131] + ((char*)this)[132] + ((char*)this)[133] + ((char*)this)[134] + ((char*)this)[135] + ((char*)this)[136] + ((char*)this)[137] + ((char*)this)[138] + ((char*)this)[139] + ((char*)this)[140] + ((char*)this)[141] + ((char*)this)[142] + ((char*)this)[143] + ((char*)this)[144] + ((char*)this)[145] + ((char*)this)[146] + ((char*)this)[147] + ((char*)this)[148] + ((char*)this)[149] + ((char*)this)[150] + ((char*)this)[151] + ((char*)this)[152] + ((char*)this)[153] + ((char*)this)[154] + ((char*)this)[155] + ((char*)this)[156] + ((char*)this)[157] + ((char*)this)[158] + ((char*)this)[159];   // inline-budget knob (dead reads): the out-of-line copy inlines the fetch / cursor assign (0x005b2ef0)
        Hash* dstH = (Hash*)&doc->CursorStack;
        Hash* s = srcH;
        if (dstH != s) {
            dstH->clear(0);
            if (s->Count != 0) {
                ((ArrayClass2<CXMLSOMCursor>*)dstH)->Assure(s->Count);   // 0x00592130
                if (dstH->Valid) {
                    int i = 0;
                    while (i < s->Count) {
                        *(CXMLSOMCursor*)dstH->GetElementRefIdx(i) = *(const CXMLSOMCursor*)s->getItemInline(i);   // 0x00592490's / 0x00592430's bodies (calls in the main, inline in the copy)
                        ++i;
                    }
                }
                dstH->Count = s->Count;
            }
        }
    }
};

bool CParamUi2DAnimation::ReadFromXMLSOM(CXMLSOMDocument& xmlDocument)   // 0x005b45b0
{
    CParamClass::ReadFromXMLSOM(xmlDocument); // 0x005b2620
    ((CXMLSOMDocumentBase*)&xmlDocument)->GetValue(CXStr("Cycle"), Cycle);   // 0x0058c990; 0x0062bae4
    ((CXMLSOMDocumentBase*)&xmlDocument)->GetValue(CXStr("Grid"), Grid);   // 0x0058c990; 0x0062badc
    ((CXMLSOMDocumentBase*)&xmlDocument)->GetValue(CXStr("Vertical"), Vertical);   // 0x0058c990; 0x0062bad0
    ((CXMLSOMDocumentBase*)&xmlDocument)->GetValue(CXStr("CellWidth"), CellWidth);   // 0x0058c8a0; 0x0062bac4
    ((CXMLSOMDocumentBase*)&xmlDocument)->GetValue(CXStr("CellHeight"), CellHeight);   // 0x0058c8a0; 0x0062bab8
    ArrayClass2<CParamFrame>* ic = &Frames;
    ic->Assure(0);   // 0x0059d560
    if (ic->Pages != 0)
        ic->Count = 0;

    {
        HashSwapper hs((Hash*)&SavedCursors, (CXMLSOMDocumentBase*)&xmlDocument);   // the saved cursors (Hash: this file's view of ArrayClass2<CXMLSOMCursor>, see its note)

        if (((CXMLSOMDocumentBase*)&xmlDocument)->CursorPush()) {   // 0x0058bbd0
            int frameIndex = 0;
            do {
                CXMLSOMCursor* cur = &((CXMLSOMDocumentBase*)&xmlDocument)->Cursor();   // 0x0058b510 (definer returns CXMLSOMCursor&)
                if (cur->Node.Node == 0) {
                    void* p = CXMLSOMNode::operator new(0x50);   // 0x00591b00 (the definer, CXMLSOMNode::operator new)
                    CXMLSOMNode* n = p ? &((CXMLSOMNode*)p)->CXMLSOMNode::CXMLSOMNode() : 0;   // 0x0058b490 (the definer's CXMLSOMNode constructor, called explicitly)
                    cur->Node.Node = n;
                    n->RefCount = 1;
                }
                CXMLSOMNode* sub = cur->Node.Node;
                if (sub->NodeType == 0) {
                    CXMLSOMCursor* cur2 = &((CXMLSOMDocumentBase*)&xmlDocument)->Cursor();   // 0x0058b510 (definer returns CXMLSOMCursor&)
                    if (cur2->Node.Node == 0) {
                        void* p = CXMLSOMNode::operator new(0x50);   // 0x00591b00 (the definer, CXMLSOMNode::operator new)
                        CXMLSOMNode* n = p ? &((CXMLSOMNode*)p)->CXMLSOMNode::CXMLSOMNode() : 0;   // 0x0058b490 (the definer's CXMLSOMNode constructor, called explicitly)
                        cur2->Node.Node = n;
                        n->RefCount = 1;
                    }
                    CXMLSOMNode* node = cur2->Node.Node;
                    if (node->Name.operator==((unsigned char*)"Frames")) {   // 0x0062bab0
                        int newIdx = frameIndex + 1;
                        SetLength_2c(ic, newIdx);
                        ic->Pages[frameIndex >> ic->PageShift][ic->PageMask & frameIndex].ReadFromXMLSOM(xmlDocument);
                        frameIndex = newIdx;
                    }
                }
            } while (((CXMLSOMDocumentBase*)&xmlDocument)->CursorNextSibling());   // 0x0058bdd0
        }
    }

    return true;
}
#pragma optimize("", on)
