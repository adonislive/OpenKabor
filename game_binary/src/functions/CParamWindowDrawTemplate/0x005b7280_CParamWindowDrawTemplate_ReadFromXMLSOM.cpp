class CXMLSOMDocument;   // the virtual document parameter (CXMLData.h)
#include "CParamClass.h"
// 0x005b7280 CParamWindowDrawTemplate::ReadFromXMLSOM (Mac, MMOBUGS EQClasses.h:3628): CParamClass's part (0x005b2620), Background (a
// TextureInfo object id: CXMLSOMDocument::GetValueObjectId 0x005c4ff0); then the seven member templates, each read from its child
// node of that name (the document's cursor stack saved in SavedCursors around each search); returns true

#pragma optimize("t", on)



#include "CXStr.h"

class CXMLSOMNode;
#include "CXMLSOMNodePtr.h"   // the real class
#include "CXMLSOMCursor.h"   // the real class
// Left on purpose (measured): local declarations of ArrayClass2.h's template (its members as declared there, no bodies).
// With ArrayClass2.h in their place (measured with CXMLSOMCursor.h, whose classes this file uses since) the function compiles to 1952 bytes, not 1984:
// the header defines members inline (the page-size init Init, 0x00592840, among them) that this file calls out of line.
template <class T> class ArrayClass2 {   // definers' declarations (ArrayClass2.h; see the note above)
public:
    void Assure(int count);   // <CXMLSOMCursor>: 0x00592130
    void CXMLSOMNode_resizeHashTable(int n);   // 0x00591cb0: name chosen for this project (not attested)
    T& GetElementRefIdx(int index) const;   // <CXMLSOMCursor>: 0x00592490
    ArrayClass2<T>& operator=(const ArrayClass2<T>& other);   // <CXMLSOMCursor>: 0x00592040
    void Init(int pageSize);   // <CXStr>: the compiler-generated copy 0x00592840 (compiler_generated.txt; defined by 0x005ad890's object)
};
template<> void ArrayClass2<CXMLSOMCursor>::CXMLSOMNode_resizeHashTable(int);   // 0x00591cb0: name chosen for this project (not attested)
class CXMLSOMNode {   // definer's declaration (CXMLSOMNode.h; not in this file's include chain)
public:
    CXMLSOMNode();   // 0x0058b490
public:
    static void* __cdecl operator new(unsigned int size);   // 0x00591b00 (the definer, CXMLSOMNode.h: ??2CXMLSOMNode@@SAPAXI@Z)
    static void __cdecl operator delete(void* p);           // 0x00591c40
    ~CXMLSOMNode();                                         // 0x004023da
};
// Left on purpose: this file's own CXMLSOMDocumentBase, with CXMLSOMDocumentBase.h's first members (names and types) and the methods
// this file calls; the header includes ArrayClass2.h, which clashes with this file's measured local ArrayClass2 declaration (C2953).
class CXMLSOMDocumentBase {   // definers' declarations (CXMLSOMDocumentBase.h; not in this file's include chain)
public:
    virtual ~CXMLSOMDocumentBase();                      // 0x0058e0b0 (vtable 0x005eadfc)
    CXMLSOMNodePtr             Root;                     // +0x04
    ArrayClass2<CXMLSOMCursor> CursorStack;              // +0x08
    CXMLSOMCursor& Cursor();   // 0x0058b510
    bool CursorPush();   // 0x0058bbd0
    bool CursorNextSibling();   // 0x0058bdd0
};
class CXMLSOMDocument {   // definer's declaration (CXMLSOMDocument.h; not in this file's include chain)
public:
    bool GetValueObjectId(CXStr cls, CXStr name, unsigned int& id);   // 0x005c4ff0
};
struct XMLColl;

struct VWnd {
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void PostDraw(XMLColl* xml);   // vtable +0x10
};

// Left on purpose: Item is this file's form of CXMLSOMCursor (the node pointer + the index) for its own local declarations (see the file's notes),
// with the assignment bodies (and their dead-read knobs) this function's code expands inline.
struct Item {   // the 8-byte element (CXMLSOMCursor: the Node pointer + the index)
    int Node;
    int ChildIdx;
    Item& CursorAssign(const Item& other)   // 0x00592430's body (CXMLSOMCursor::operator=): the Node assign + the index
    {
        *this = other;   // 0x0058b990
        ChildIdx = other.ChildIdx;
        return *this;
    }
    Item& operator=(const Item& other);   // 0x0058b990's body (CXMLSOMNodePtr::operator=), inline below
};
// Left on purpose (measured): the cursor / node reads go through int* (CXMLSOMNodePtr::operator-> inlined: the node made when missing with RefCount 1,
// then its NodeType and Name, CXMLSOMNode.h's +0x00 / +0x04 / +0x4C); typed (CXMLSOMCursor* / CXMLSOMNode*) the object's first code section is 1904 bytes, not 1984
// Left on purpose (measured): the inline CXMLSOMNodePtr::operator= body (0x0058b990's) keeps its int locals (old / src: the node pointers, +0x4C their
// RefCount); on CXMLSOMNode* locals this object's code changes.
inline Item& Item::operator=(const Item& other)   // 0x0058b990's body
{
    Item* source = (Item*)&other;
    if (this != source) {
        ((CXMLSOMNodePtr*)source)->Assure();   // 0x0058b250
        int old = Node;
        int newObj = source->Node;
        if (old != newObj) {
            if (old) {
                int refcount = *(int*)(old + 0x4c);
                refcount--;
                // Left on purpose (measured): the Node pointer's count through int (see the note above the function)
                *(int*)(old + 0x4c) = refcount;
                int obj2 = Node;
                int rc = *(int*)(obj2 + 0x4c);
                if (rc <= 0 && obj2) {
                    ((CXMLSOMNode*)obj2)->~CXMLSOMNode();   // 0x004023da
                    CXMLSOMNode::operator delete((void*)obj2);   // 0x00591c40
                }
            }
            int src = source->Node;
            Node = src;
            if (src) {
                (*(int*)(src + 0x4c))++;
            }
        }
    }
    return *this;
}

// FinalGuard's cursor assign: CXMLSOMCursor::operator= 0x00592430 under its real name,
// inline here with the view's knob; this file's out-of-line copy is ??4CXMLSOMCursor@@QAEAAV0@ABV0@@Z (pick-any)
inline CXMLSOMCursor& CXMLSOMCursor::operator=(const CXMLSOMCursor& other)   // 0x00592430
{
    int dw = ((char*)this)[0] + ((char*)this)[1] + ((char*)this)[2] + ((char*)this)[3] + ((char*)this)[4] + ((char*)this)[5] + ((char*)this)[6] + ((char*)this)[7] + ((char*)this)[8] + ((char*)this)[9] + ((char*)this)[10] + ((char*)this)[11] + ((char*)this)[12] + ((char*)this)[13] + ((char*)this)[14] + ((char*)this)[15] + ((char*)this)[16] + ((char*)this)[17] + ((char*)this)[18] + ((char*)this)[19] + ((char*)this)[20] + ((char*)this)[21] + ((char*)this)[22] + ((char*)this)[23] + ((char*)this)[24] + ((char*)this)[25] + ((char*)this)[26] + ((char*)this)[27] + ((char*)this)[28] + ((char*)this)[29] + ((char*)this)[30] + ((char*)this)[31] + ((char*)this)[32] + ((char*)this)[33] + ((char*)this)[34] + ((char*)this)[35] + ((char*)this)[36] + ((char*)this)[37] + ((char*)this)[38] + ((char*)this)[39] + ((char*)this)[40] + ((char*)this)[41] + ((char*)this)[42] + ((char*)this)[43] + ((char*)this)[44] + ((char*)this)[45] + ((char*)this)[46] + ((char*)this)[47] + ((char*)this)[48] + ((char*)this)[49] + ((char*)this)[50] + ((char*)this)[51] + ((char*)this)[52] + ((char*)this)[53] + ((char*)this)[54] + ((char*)this)[55] + ((char*)this)[56] + ((char*)this)[57] + ((char*)this)[58] + ((char*)this)[59] + ((char*)this)[60] + ((char*)this)[61] + ((char*)this)[62] + ((char*)this)[63] + ((char*)this)[64] + ((char*)this)[65] + ((char*)this)[66] + ((char*)this)[67] + ((char*)this)[68] + ((char*)this)[69] + ((char*)this)[70] + ((char*)this)[71];   // inline-cost knob (dead reads, DCE'd), as the view had it
    ((Item*)this)->CursorAssign(*(const Item*)&other);   // 0x00592430; the node assign + the index
    return *this;
}

// Left on purpose (measured): HashTable is this function's form of its class's ArrayClass2<CXMLSOMCursor> member (the saved cursors) for
// two members the template cannot hold beside its own: AssignFrom (0x00592040), a second copy of 0x00592040's body without the real operator='s dead-read
// knob (FinalGuard's assign, inline in the main as eqgame's; with FinalGuard on the real operator= instead, the function is 1888 bytes, not
// 1984), and clearForAssign (CXMLSOMNode_resizeHashTable one inline level deeper: HT_ASSIGN's clear). Its ctor calls the out-of-line page-size
// init 0x00592840, which this file's local ArrayClass2 declaration keeps out of line (measured there).
struct HashTable {
    int PageSize;       // +0x00
    unsigned int PageMask;  // +0x04
    int PageShift;          // +0x08
    CXMLSOMCursor** Pages;   // +0x0c
    int Count;           // +0x10
    int PageCount;       // +0x14
    char Valid;   // +0x18
    HashTable& AssignFrom(const HashTable& other)   // FinalGuard's array assign (0x00592040's body): inline in the main and in the copy
    {
        HashTable* d = this;
        HashTable* s = (HashTable*)&other;
        if (d != s) {
            int zero = 0;
            ((ArrayClass2<CXMLSOMCursor>*)(d))->Assure(zero);   // 0x00592130
            if (d->Pages != (CXMLSOMCursor**)zero) {
                d->Count = zero;
            }
            if (s->Count != zero) {
                ((ArrayClass2<CXMLSOMCursor>*)(d))->Assure(s->Count);   // 0x00592130
                if (d->Valid) {
                    int i = zero;
                    while (i < s->Count) {
                        ((ArrayClass2<CXMLSOMCursor>*)d)->GetElementRefIdx(i) = s->Pages[i >> s->PageShift][s->PageMask & i];   // 0x00592490 / 0x00592430
                        ++i;
                    }
                }
                d->Count = s->Count;
            }
        }
        return *this;
    }
    HashTable(int cap) { ((ArrayClass2<CXStr>*)this)->Init(cap); }   // 0x00592840
    void clearForAssign() { ((ArrayClass2<CXMLSOMCursor>*)this)->CXMLSOMNode_resizeHashTable(0); }   // HT_ASSIGN's clear one inline level deeper (a call in the main, as eqgame's)
};
// 0x00591cb0: name chosen for this project (not attested)
template<> inline void ArrayClass2<CXMLSOMCursor>::CXMLSOMNode_resizeHashTable(int n)   // 0x00591cb0
{
    int dk = ((char*)this)[0] + ((char*)this)[1] + ((char*)this)[2] + ((char*)this)[3] + ((char*)this)[4] + ((char*)this)[5] + ((char*)this)[6] + ((char*)this)[7] + ((char*)this)[8] + ((char*)this)[9] + ((char*)this)[10] + ((char*)this)[11] + ((char*)this)[12] + ((char*)this)[13] + ((char*)this)[14] + ((char*)this)[15] + ((char*)this)[16] + ((char*)this)[17] + ((char*)this)[18] + ((char*)this)[19] + ((char*)this)[20] + ((char*)this)[21] + ((char*)this)[22] + ((char*)this)[23] + ((char*)this)[24] + ((char*)this)[25] + ((char*)this)[26] + ((char*)this)[27] + ((char*)this)[28] + ((char*)this)[29] + ((char*)this)[30] + ((char*)this)[31] + ((char*)this)[32] + ((char*)this)[33] + ((char*)this)[34] + ((char*)this)[35] + ((char*)this)[36] + ((char*)this)[37] + ((char*)this)[38] + ((char*)this)[39] + ((char*)this)[40] + ((char*)this)[41] + ((char*)this)[42] + ((char*)this)[43] + ((char*)this)[44] + ((char*)this)[45] + ((char*)this)[46] + ((char*)this)[47];   // inline-cost knob (dead reads, DCE'd)
    ((ArrayClass2<CXMLSOMCursor>*)this)->Assure(n);   // 0x00592130
    if (((HashTable*)this)->Pages != 0) {
        ((HashTable*)this)->Count = n;
    }
}
// ArrayClass2<CXMLSOMCursor>::GetElementRefIdx 0x00592490 under its real name, the view's body and knob as a file-local specialization (direct casts,
// no local: a local raises the inline cost; knob 74: the main declines its 7 sites as eqgame, the guard copies inline; 70-78 work), so this file's out-of-line copy is 0x00592490's ?GetElementRefIdx@?$ArrayClass2@VCXMLSOMCursor@@@@QBEAAVCXMLSOMCursor@@H@Z
template<> inline CXMLSOMCursor& ArrayClass2<CXMLSOMCursor>::GetElementRefIdx(int idx) const   // 0x00592490
{
    int df = ((char*)this)[0] + ((char*)this)[1] + ((char*)this)[2] + ((char*)this)[3] + ((char*)this)[4] + ((char*)this)[5] + ((char*)this)[6] + ((char*)this)[7] + ((char*)this)[8] + ((char*)this)[9] + ((char*)this)[10] + ((char*)this)[11] + ((char*)this)[12] + ((char*)this)[13] + ((char*)this)[14] + ((char*)this)[15] + ((char*)this)[16] + ((char*)this)[17] + ((char*)this)[18] + ((char*)this)[19] + ((char*)this)[20] + ((char*)this)[21] + ((char*)this)[22] + ((char*)this)[23] + ((char*)this)[24] + ((char*)this)[25] + ((char*)this)[26] + ((char*)this)[27] + ((char*)this)[28] + ((char*)this)[29] + ((char*)this)[30] + ((char*)this)[31] + ((char*)this)[32] + ((char*)this)[33] + ((char*)this)[34] + ((char*)this)[35] + ((char*)this)[36] + ((char*)this)[37] + ((char*)this)[38] + ((char*)this)[39] + ((char*)this)[40] + ((char*)this)[41] + ((char*)this)[42] + ((char*)this)[43] + ((char*)this)[44] + ((char*)this)[45] + ((char*)this)[46] + ((char*)this)[47] + ((char*)this)[48] + ((char*)this)[49] + ((char*)this)[50] + ((char*)this)[51] + ((char*)this)[52] + ((char*)this)[53] + ((char*)this)[54] + ((char*)this)[55] + ((char*)this)[56] + ((char*)this)[57] + ((char*)this)[58] + ((char*)this)[59] + ((char*)this)[60] + ((char*)this)[61] + ((char*)this)[62] + ((char*)this)[63] + ((char*)this)[64] + ((char*)this)[65] + ((char*)this)[66] + ((char*)this)[67] + ((char*)this)[68] + ((char*)this)[69] + ((char*)this)[70] + ((char*)this)[71] + ((char*)this)[72] + ((char*)this)[73];   // inline-cost knob (dead reads, DCE'd)
    return ((HashTable*)this)->Pages[idx >> ((HashTable*)this)->PageShift][((HashTable*)this)->PageMask & idx];
}

// ~ListGuard = ArrayClass2<CXMLSOMCursor>::operator= 0x00592040 -> Item::CursorAssign (0x00592430's body) -> Item::operator= (0x0058b990's
// body), all inline: its out-of-line copy inlines all
// three (the binary's 0x005b2ef0); the knob below makes the main's ListGuard dtor sites call the array assign out of line
// (0x00592040), as the original's. (AGuard / FinalGuard keep their hand forms.)
template<> inline ArrayClass2<CXMLSOMCursor>& ArrayClass2<CXMLSOMCursor>::operator=(const ArrayClass2<CXMLSOMCursor>& other)   // 0x00592040's body, file-local under its real name (the knob
// makes the ListGuard dtor sites call it out of line, as eqgame's; its copy folds onto 0x00592040)
{
    int dk = ((char*)this)[0] + ((char*)this)[1] + ((char*)this)[2] + ((char*)this)[3] + ((char*)this)[4] + ((char*)this)[5] + ((char*)this)[6] + ((char*)this)[7] + ((char*)this)[8] + ((char*)this)[9] + ((char*)this)[10] + ((char*)this)[11] + ((char*)this)[12] + ((char*)this)[13] + ((char*)this)[14] + ((char*)this)[15] + ((char*)this)[16] + ((char*)this)[17] + ((char*)this)[18] + ((char*)this)[19] + ((char*)this)[20] + ((char*)this)[21] + ((char*)this)[22] + ((char*)this)[23] + ((char*)this)[24] + ((char*)this)[25] + ((char*)this)[26] + ((char*)this)[27] + ((char*)this)[28] + ((char*)this)[29] + ((char*)this)[30] + ((char*)this)[31] + ((char*)this)[32] + ((char*)this)[33] + ((char*)this)[34] + ((char*)this)[35] + ((char*)this)[36] + ((char*)this)[37] + ((char*)this)[38] + ((char*)this)[39] + ((char*)this)[40] + ((char*)this)[41] + ((char*)this)[42] + ((char*)this)[43] + ((char*)this)[44] + ((char*)this)[45] + ((char*)this)[46] + ((char*)this)[47];   // inline-cost knob (dead reads, DCE'd)
    HashTable* d2 = (HashTable*)this;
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
                        Item* se = (Item*)&s2->Pages[i >> s2->PageShift][s2->PageMask & i];
                        Item* de = (Item*)&d2->Pages[i >> d2->PageShift][d2->PageMask & i];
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

// Left on purpose (measured): ZeroField is CXStr (a string) in this file's own form; as CXStr (its header's fields at
// the same offsets) this function's code changes.
// It also carries inline member bodies that this function's code expands.
struct ZeroField {
    int rep;
    ZeroField(int v) : rep(v) {}
};

// Left on purpose (measured): Element is CXMLSOMNode (a node) in this file's own form; as CXMLSOMNode (its header's fields at
// the same offsets) the file does not compile (C2039: 'RefCount' : is not a member of 'CXMLSOMNode');
// this file declares its own CXMLSOMNode (see its note), which does not carry the fields this view reaches.
// It also carries inline member bodies that this function's code expands.
struct Element {
    int NodeType;             // +0x00
    int Name;             // +0x04
    ZeroField Value;       // +0x08
    HashTable Attributes;          // +0x0c
    HashTable Children;          // +0x28
    int SourceFile;            // +0x44
    int SourceLine;            // +0x48
    int RefCount;            // +0x4c
    void* operator new(unsigned int sz) { return CXMLSOMNode::operator new(sz); }   // 0x00591b00 (the definer, CXMLSOMNode::operator new)
    Element() : Name(0), Value(Name), Attributes(0x20), Children(0x20)
    {
        SourceFile = 0;
        RefCount = 1;
        NodeType = 0;
        SourceLine = -1;
    }
};

struct XMLColl {
};

// the array assign written out (DST = SRC), its clear through clearForAssign (CXMLSOMNode_resizeHashTable 0x00591cb0)
#define HT_ASSIGN(DST, SRC) \
    if ((DST) != (SRC)) { \
        ((HashTable*)((DST)))->clearForAssign(); \
        if ((SRC)->Count != 0) { \
            ((ArrayClass2<CXMLSOMCursor>*)((DST)))->Assure((SRC)->Count); /* 0x00592130 */ \
            if ((DST)->Valid) { \
                int i = 0; \
                while (i < (SRC)->Count) { \
                    ((ArrayClass2<CXMLSOMCursor>*)(DST))->GetElementRefIdx(i).operator=(((ArrayClass2<CXMLSOMCursor>*)(SRC))->GetElementRefIdx(i)); /* 0x00592490 (2), 0x00592430 */ \
                    ++i; \
                } \
            } \
            (DST)->Count = (SRC)->Count; \
        } \
    }

// the document's cursor stack (+8) from the guard's stored document (as in 0x005b2ef0)
#define XCL(BASE) ((HashTable*)((char*)(BASE) + 8))

// Left on purpose: ListGuard is one of this function's local copies of the XML cursor-stack guard (CXMLSOMCursorSave's job: the
// document's cursor stack saved, then copied back at scope end); each guard here expands its own ctor / dtor body inline,
// with its own dead-read knob, which no single class gives (CXMLSOMCursorSave.h declares only the out-of-line dtor 0x0058c480).
struct ListGuard {   // {the saved cursors, the document}, as the unwind funclet 0x005b2ef0 reads them
    HashTable* a;   // +0 componentList
    XMLColl* b;     // +4 xml
    ListGuard(HashTable* s_, XMLColl* d_, HashTable* dc_) : a(s_), b(d_) { ((ArrayClass2<CXMLSOMCursor>*)(a))->operator=(*(ArrayClass2<CXMLSOMCursor>*)(dc_)); }   // 0x00592040
    ~ListGuard()
    {
        *(ArrayClass2<CXMLSOMCursor>*)XCL(b) = *(ArrayClass2<CXMLSOMCursor>*)a;   // 0x00592040's body (ArrayClass2<CXMLSOMCursor>::operator=; out of line in the main, inline in the copy 0x005b2ef0)
    }
};

// Left on purpose: AGuard is one of this function's local copies of the XML cursor-stack guard (CXMLSOMCursorSave's job: the
// document's cursor stack saved, then copied back at scope end); each guard here expands its own ctor / dtor body inline,
// with its own dead-read knob, which no single class gives (CXMLSOMCursorSave.h declares only the out-of-line dtor 0x0058c480).
struct AGuard {      // Border's guard: the array assign written out in ctor and dtor
    HashTable* a;
    XMLColl* b;
    AGuard(HashTable* a_, XMLColl* b_, HashTable* bc_) : a(a_), b(b_) { HT_ASSIGN(a, bc_) }
    ~AGuard()
    {
        int dd = ((char*)this)[0] + ((char*)this)[1] + ((char*)this)[2] + ((char*)this)[3] + ((char*)this)[4] + ((char*)this)[5] + ((char*)this)[6] + ((char*)this)[7] + ((char*)this)[8] + ((char*)this)[9] + ((char*)this)[10] + ((char*)this)[11] + ((char*)this)[12] + ((char*)this)[13] + ((char*)this)[14] + ((char*)this)[15] + ((char*)this)[16] + ((char*)this)[17] + ((char*)this)[18] + ((char*)this)[19] + ((char*)this)[20] + ((char*)this)[21] + ((char*)this)[22] + ((char*)this)[23] + ((char*)this)[24] + ((char*)this)[25] + ((char*)this)[26] + ((char*)this)[27] + ((char*)this)[28] + ((char*)this)[29] + ((char*)this)[30] + ((char*)this)[31] + ((char*)this)[32] + ((char*)this)[33] + ((char*)this)[34] + ((char*)this)[35] + ((char*)this)[36] + ((char*)this)[37] + ((char*)this)[38] + ((char*)this)[39] + ((char*)this)[40] + ((char*)this)[41] + ((char*)this)[42] + ((char*)this)[43] + ((char*)this)[44] + ((char*)this)[45] + ((char*)this)[46] + ((char*)this)[47] + ((char*)this)[48] + ((char*)this)[49] + ((char*)this)[50] + ((char*)this)[51] + ((char*)this)[52] + ((char*)this)[53] + ((char*)this)[54] + ((char*)this)[55] + ((char*)this)[56] + ((char*)this)[57] + ((char*)this)[58] + ((char*)this)[59] + ((char*)this)[60] + ((char*)this)[61] + ((char*)this)[62] + ((char*)this)[63] + ((char*)this)[64] + ((char*)this)[65] + ((char*)this)[66] + ((char*)this)[67] + ((char*)this)[68] + ((char*)this)[69] + ((char*)this)[70] + ((char*)this)[71] + ((char*)this)[72] + ((char*)this)[73] + ((char*)this)[74] + ((char*)this)[75] + ((char*)this)[76] + ((char*)this)[77] + ((char*)this)[78] + ((char*)this)[79] + ((char*)this)[80] + ((char*)this)[81] + ((char*)this)[82] + ((char*)this)[83] + ((char*)this)[84] + ((char*)this)[85] + ((char*)this)[86] + ((char*)this)[87] + ((char*)this)[88] + ((char*)this)[89] + ((char*)this)[90] + ((char*)this)[91] + ((char*)this)[92] + ((char*)this)[93] + ((char*)this)[94] + ((char*)this)[95] + ((char*)this)[96] + ((char*)this)[97] + ((char*)this)[98] + ((char*)this)[99] + ((char*)this)[100] + ((char*)this)[101] + ((char*)this)[102] + ((char*)this)[103] + ((char*)this)[104] + ((char*)this)[105] + ((char*)this)[106] + ((char*)this)[107] + ((char*)this)[108] + ((char*)this)[109] + ((char*)this)[110] + ((char*)this)[111] + ((char*)this)[112] + ((char*)this)[113] + ((char*)this)[114] + ((char*)this)[115] + ((char*)this)[116] + ((char*)this)[117] + ((char*)this)[118] + ((char*)this)[119] + ((char*)this)[120] + ((char*)this)[121] + ((char*)this)[122] + ((char*)this)[123] + ((char*)this)[124] + ((char*)this)[125] + ((char*)this)[126] + ((char*)this)[127] + ((char*)this)[128] + ((char*)this)[129] + ((char*)this)[130] + ((char*)this)[131] + ((char*)this)[132] + ((char*)this)[133] + ((char*)this)[134] + ((char*)this)[135] + ((char*)this)[136] + ((char*)this)[137] + ((char*)this)[138] + ((char*)this)[139] + ((char*)this)[140] + ((char*)this)[141] + ((char*)this)[142] + ((char*)this)[143] + ((char*)this)[144] + ((char*)this)[145] + ((char*)this)[146] + ((char*)this)[147] + ((char*)this)[148] + ((char*)this)[149] + ((char*)this)[150] + ((char*)this)[151] + ((char*)this)[152] + ((char*)this)[153] + ((char*)this)[154] + ((char*)this)[155] + ((char*)this)[156] + ((char*)this)[157] + ((char*)this)[158] + ((char*)this)[159] + ((char*)this)[160] + ((char*)this)[161] + ((char*)this)[162] + ((char*)this)[163] + ((char*)this)[164] + ((char*)this)[165] + ((char*)this)[166] + ((char*)this)[167] + ((char*)this)[168] + ((char*)this)[169] + ((char*)this)[170] + ((char*)this)[171] + ((char*)this)[172] + ((char*)this)[173] + ((char*)this)[174] + ((char*)this)[175] + ((char*)this)[176] + ((char*)this)[177] + ((char*)this)[178] + ((char*)this)[179] + ((char*)this)[180] + ((char*)this)[181] + ((char*)this)[182] + ((char*)this)[183] + ((char*)this)[184] + ((char*)this)[185] + ((char*)this)[186] + ((char*)this)[187] + ((char*)this)[188] + ((char*)this)[189] + ((char*)this)[190] + ((char*)this)[191] + ((char*)this)[192] + ((char*)this)[193] + ((char*)this)[194] + ((char*)this)[195] + ((char*)this)[196] + ((char*)this)[197] + ((char*)this)[198] + ((char*)this)[199] + ((char*)this)[200] + ((char*)this)[201] + ((char*)this)[202] + ((char*)this)[203] + ((char*)this)[204] + ((char*)this)[205] + ((char*)this)[206] + ((char*)this)[207] + ((char*)this)[208] + ((char*)this)[209] + ((char*)this)[210] + ((char*)this)[211] + ((char*)this)[212] + ((char*)this)[213] + ((char*)this)[214] + ((char*)this)[215] + ((char*)this)[216] + ((char*)this)[217] + ((char*)this)[218] + ((char*)this)[219] + ((char*)this)[220] + ((char*)this)[221] + ((char*)this)[222] + ((char*)this)[223];   // inline-cost knob (dead reads, DCE'd)
        HashTable* d = XCL(b);
        HashTable* s = a;
        if (d != s) {
            ((ArrayClass2<CXMLSOMCursor>*)(d))->CXMLSOMNode_resizeHashTable(0);   // 0x00591cb0's body
            if (s->Count != 0) {
                ((ArrayClass2<CXMLSOMCursor>*)(d))->Assure(s->Count);   // 0x00592130
                if (d->Valid) {
                    int i = 0;
                    while (i < s->Count) {
                        ((ArrayClass2<CXMLSOMCursor>*)d)->GetElementRefIdx(i) = ((ArrayClass2<CXMLSOMCursor>*)s)->GetElementRefIdx(i);   // 0x00592490's (2) / 0x00592430's bodies (calls in the main, inline in the copy 0x005b2ef0)
                        ++i;
                    }
                }
                d->Count = s->Count;
            }
        }
    }
};

// Left on purpose: FinalGuard is a local helper of this CParam function for its class's ArrayClass2<CXMLSOMCursor> member (the saved cursors), used around 0x00592040; it goes with that function's own conversion (XML family work).
struct FinalGuard {  // Titlebar's guard: the array assign written out in the ctor, AssignFrom (0x00592040's body) in the dtor
    HashTable* a;
    XMLColl* b;
    FinalGuard(HashTable* a_, XMLColl* b_, HashTable* bc_) : a(a_), b(b_) { HT_ASSIGN(a, bc_) }
    ~FinalGuard() { int dd = ((char*)this)[0] + ((char*)this)[1] + ((char*)this)[2] + ((char*)this)[3] + ((char*)this)[4] + ((char*)this)[5] + ((char*)this)[6] + ((char*)this)[7] + ((char*)this)[8] + ((char*)this)[9] + ((char*)this)[10] + ((char*)this)[11] + ((char*)this)[12] + ((char*)this)[13] + ((char*)this)[14] + ((char*)this)[15] + ((char*)this)[16] + ((char*)this)[17] + ((char*)this)[18] + ((char*)this)[19] + ((char*)this)[20] + ((char*)this)[21] + ((char*)this)[22] + ((char*)this)[23] + ((char*)this)[24] + ((char*)this)[25] + ((char*)this)[26] + ((char*)this)[27] + ((char*)this)[28] + ((char*)this)[29] + ((char*)this)[30] + ((char*)this)[31] + ((char*)this)[32] + ((char*)this)[33] + ((char*)this)[34] + ((char*)this)[35] + ((char*)this)[36] + ((char*)this)[37] + ((char*)this)[38] + ((char*)this)[39] + ((char*)this)[40] + ((char*)this)[41] + ((char*)this)[42] + ((char*)this)[43] + ((char*)this)[44] + ((char*)this)[45] + ((char*)this)[46] + ((char*)this)[47] + ((char*)this)[48] + ((char*)this)[49] + ((char*)this)[50] + ((char*)this)[51] + ((char*)this)[52] + ((char*)this)[53] + ((char*)this)[54] + ((char*)this)[55] + ((char*)this)[56] + ((char*)this)[57] + ((char*)this)[58] + ((char*)this)[59] + ((char*)this)[60] + ((char*)this)[61] + ((char*)this)[62] + ((char*)this)[63] + ((char*)this)[64] + ((char*)this)[65] + ((char*)this)[66] + ((char*)this)[67] + ((char*)this)[68] + ((char*)this)[69] + ((char*)this)[70] + ((char*)this)[71] + ((char*)this)[72] + ((char*)this)[73] + ((char*)this)[74] + ((char*)this)[75] + ((char*)this)[76] + ((char*)this)[77] + ((char*)this)[78] + ((char*)this)[79] + ((char*)this)[80] + ((char*)this)[81] + ((char*)this)[82] + ((char*)this)[83] + ((char*)this)[84] + ((char*)this)[85] + ((char*)this)[86] + ((char*)this)[87] + ((char*)this)[88] + ((char*)this)[89] + ((char*)this)[90] + ((char*)this)[91] + ((char*)this)[92] + ((char*)this)[93] + ((char*)this)[94] + ((char*)this)[95] + ((char*)this)[96] + ((char*)this)[97] + ((char*)this)[98] + ((char*)this)[99] + ((char*)this)[100] + ((char*)this)[101] + ((char*)this)[102] + ((char*)this)[103] + ((char*)this)[104] + ((char*)this)[105] + ((char*)this)[106] + ((char*)this)[107] + ((char*)this)[108] + ((char*)this)[109] + ((char*)this)[110] + ((char*)this)[111] + ((char*)this)[112] + ((char*)this)[113] + ((char*)this)[114] + ((char*)this)[115] + ((char*)this)[116] + ((char*)this)[117] + ((char*)this)[118] + ((char*)this)[119] + ((char*)this)[120] + ((char*)this)[121] + ((char*)this)[122] + ((char*)this)[123] + ((char*)this)[124] + ((char*)this)[125] + ((char*)this)[126] + ((char*)this)[127]; XCL(b)->AssignFrom(*a); }   // 0x00592040's body (HashTable::AssignFrom) inline (the binary's 0x005b2ef0)
};

// Left on purpose (measured, see the note above the function below): FIND_COMPONENT reads the cursor and its node through int*
// (CXMLSOMNodePtr::operator-> inlined: the node made with RefCount 1 at +0x4C, then its Name at +4).
#define FIND_COMPONENT(STR, OFF) \
    { \
        char hasMoreElements = ((CXMLSOMDocumentBase*)&xml)->CursorPush(); /* 0x0058bbd0 */ \
        if (hasMoreElements) { \
          do { \
            int* slot = (int*)&((CXMLSOMDocumentBase*)&xml)->Cursor(); /* 0x0058b510 */ \
            if (*slot == 0) { \
                void* p = CXMLSOMNode::operator new(0x50); /* 0x00591b00 */ \
                int n = p ? (int)&((CXMLSOMNode*)p)->CXMLSOMNode::CXMLSOMNode() : 0; /* 0x0058b490 the CXMLSOMNode constructor, called explicitly */ \
                *slot = n; \
                *(int*)(n + 0x4c) = 1; \
            } \
            /* Left on purpose (measured, see the notes above): the cursor and its node through int* */ \
            int* node = (int*)*slot; \
            if (*node == 0) { \
                int* slot2 = (int*)&((CXMLSOMDocumentBase*)&xml)->Cursor(); /* 0x0058b510 */ \
                if (*slot2 == 0) { \
                    void* p2 = CXMLSOMNode::operator new(0x50); /* 0x00591b00 */ \
                    int n2 = p2 ? (int)&((CXMLSOMNode*)p2)->CXMLSOMNode::CXMLSOMNode() : 0; /* 0x0058b490 the CXMLSOMNode constructor, called explicitly */ \
                    *slot2 = n2; \
                    *(int*)(n2 + 0x4c) = 1; \
                } \
                int node2 = *slot2; \
                if (((CXStr*)(node2 + 4))->operator==((unsigned char*)STR)) { \
                    ((VWnd*)((char*)this + OFF))->PostDraw((XMLColl*)&xml); \
                    break; \
                } \
            } \
            hasMoreElements = ((CXMLSOMDocumentBase*)&xml)->CursorNextSibling(); /* 0x0058bdd0 */ \
          } while (hasMoreElements); \
        } \
    }

// the real class, minimal (this file has its own ArrayClass2 / CXMLSOM* views, so not the full CParamWindowDrawTemplate.h)
// Left on purpose: this file keeps its own local declarations (the R7 route; CParamWindowDrawTemplate.h conflicts with them,
// measured), so the template's members are reached by offset: +0x20 Background, +0x24 VSBTemplate, +0x188
// HSBTemplate, +0x2EC CloseBox, +0x334 MinimizeBox, +0x37C TileBox, +0x3C4 Border, +0x428 Titlebar, +0x48C SavedCursors
// (CParamWindowDrawTemplate.h); PostDraw is their ReadFromXMLSOM (slot 4).
struct CParamWindowDrawTemplate : CParamClass {
    virtual bool ReadFromXMLSOM(CXMLSOMDocument&);   // 0x005b7280 slot 4
};

bool CParamWindowDrawTemplate::ReadFromXMLSOM(CXMLSOMDocument& xml)   // 0x005b7280
{
    CParamClass::ReadFromXMLSOM(xml); // 0x005b2620
    // Left on purpose (measured, see the note above the class): the template's members by offset (+0x20 Background, +0x48C
    // SavedCursors) and the document's cursor stack at +8, in this file's own HashTable form
    ((CXMLSOMDocument*)&xml)->GetValueObjectId(CXStr("Background"), CXStr("TextureInfo"),   // 0x005c4ff0; 0x0062bba0; 0x0062ba64
                      *(unsigned int*)((char*)this + 0x20));

#define componentList ((HashTable*)((char*)this + 0x48c))
    // Left on purpose (measured): the document's cursor stack (+8) as a macro, not a local; as a local the function's registers change
#define xmlComponentList ((HashTable*)((char*)&xml + 8))

    // VSBTemplate (this+0x24; the node checks through CXMLSOMNodePtr::Assure 0x0058b250)
    {
        ListGuard g((HashTable*)((char*)this + 0x48c), (XMLColl*)&xml, xmlComponentList);
        char hasMoreElements = ((CXMLSOMDocumentBase*)&xml)->CursorPush();   // 0x0058bbd0
        if (hasMoreElements) {
          do {
            // Left on purpose (measured, see the note above): the cursor and its node through int*
            int* slot = (int*)&((CXMLSOMDocumentBase*)&xml)->Cursor();   // 0x0058b510
            ((CXMLSOMNodePtr*)slot)->Assure();   // 0x0058b250
            int* node = (int*)*slot;
            if (*node == 0) {
                // Left on purpose (measured, see the note above): the cursor and its node through int*
                int* slot2 = (int*)&((CXMLSOMDocumentBase*)&xml)->Cursor();   // 0x0058b510
                ((CXMLSOMNodePtr*)slot2)->Assure();   // 0x0058b250
                int node2 = *slot2;
                if (((CXStr*)(node2 + 4))->operator==((unsigned char*)"VSBTemplate")) {   // 0x0062bce8
                    ((VWnd*)((char*)this + 0x24))->PostDraw((XMLColl*)&xml);
                    break;
                }
            }
            hasMoreElements = ((CXMLSOMDocumentBase*)&xml)->CursorNextSibling();   // 0x0058bdd0
          } while (hasMoreElements);
        }
    }

    { ListGuard g(componentList, (XMLColl*)&xml, xmlComponentList); FIND_COMPONENT("HSBTemplate", 0x188) }   // HSBTemplate; 0x0062bcdc
    { ListGuard g(componentList, (XMLColl*)&xml, xmlComponentList); FIND_COMPONENT("CloseBox", 0x2ec) }   // CloseBox; 0x0062bcd0
    { ListGuard g(componentList, (XMLColl*)&xml, xmlComponentList); FIND_COMPONENT("MinimizeBox", 0x334) }   // MinimizeBox; 0x0062bcc4
    { ListGuard g(componentList, (XMLColl*)&xml, xmlComponentList); FIND_COMPONENT("TileBox", 0x37c) }   // TileBox; 0x0062bcbc

    { AGuard g(componentList, (XMLColl*)&xml, xmlComponentList); FIND_COMPONENT("Border", 0x3c4) }       // Border (AGuard); 0x0062bcb4

    // Titlebar (this+0x428; FinalGuard; the inner node made as Element)
    {
        FinalGuard g(componentList, (XMLColl*)&xml, xmlComponentList);
        char hasMoreElements = ((CXMLSOMDocumentBase*)&xml)->CursorPush();   // 0x0058bbd0
        if (hasMoreElements) {
          do {
            // Left on purpose (measured, see the note above): the cursor and its node through int*
            int* slot = (int*)&((CXMLSOMDocumentBase*)&xml)->Cursor();   // 0x0058b510
            if (*slot == 0) {
                void* p = CXMLSOMNode::operator new(0x50);   // 0x00591b00 (the definer, CXMLSOMNode::operator new)
                int n = p ? (int)&((CXMLSOMNode*)p)->CXMLSOMNode::CXMLSOMNode() : 0;   // 0x0058b490 the CXMLSOMNode constructor, called explicitly
                *slot = n;
                *(int*)(n + 0x4c) = 1;
            }
            int* node = (int*)*slot;
            if (*node == 0) {
                // Left on purpose (measured, see the note above): the cursor and its node through int*
                int* slot2 = (int*)&((CXMLSOMDocumentBase*)&xml)->Cursor();   // 0x0058b510
                if (*slot2 == 0) {
                    Element* e = new Element();
                    *slot2 = (int)e;
                    e->RefCount = 1;
                }
                int node2 = *slot2;
                if (((CXStr*)(node2 + 4))->operator==((unsigned char*)"Titlebar")) {   // 0x0062bca8
                    ((VWnd*)((char*)this + 0x428))->PostDraw((XMLColl*)&xml);
                    break;
                }
            }
            hasMoreElements = ((CXMLSOMDocumentBase*)&xml)->CursorNextSibling();   // 0x0058bdd0
          } while (hasMoreElements);
        }
    }

    return 1;
}
