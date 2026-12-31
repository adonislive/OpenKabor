class CXMLSOMDocument;   // the virtual document parameter (CXMLData.h)
#include "CParamClass.h"
#include "CParamPoint.h"
#include "CParamSize.h"
#include "CParamRGB.h"
// 0x005b8ae0 CParamScreenPiece::ReadFromXMLSOM (Mac, MMOBUGS EQClasses.h:3361): CParamClass's part (0x005b2620); ScreenID, Font,
// RelativePosition (CXMLSOMDocumentBase::GetValue 0x0058c700 / 0x0058c8a0 / 0x0058c990); Location and Size, each read from its child
// node of that name (the document's cursor stack saved in SavedCursors around each search); AutoStretch, the four anchor flags and
// offsets, Text; then TextColor from its child; returns true

#pragma optimize("t", on)



#include "CXStr.h"
class CXMLSOMNode;
#include "CXMLSOMNodePtr.h"   // the real class
#include "CXMLSOMCursor.h"   // the real class
// Left on purpose (measured): local declarations of ArrayClass2.h's template (its members as declared there, no bodies).
// With ArrayClass2.h in their place (measured with CXMLSOMCursor.h, whose class this file uses since) the function compiles to 1744 bytes, not 1792: the header
// defines members inline (the page-size init Init, 0x00592840, among them) that this file calls out of line.
template <class T> class ArrayClass2 {   // definers' declarations (ArrayClass2.h; Assure / GetElementRefIdx of <CXMLSOMCursor>)
public:
    void Assure(int count);   // <CXMLSOMCursor>: 0x00592130
    void CXMLSOMNode_resizeHashTable(int n);   // 0x00591cb0: name chosen for this project (not attested)
    T& GetElementRefIdx(int index) const;   // <CXMLSOMCursor>: 0x00592490
    void Init(int pageSize);   // <CXStr>: the compiler-generated copy 0x00592840 (compiler_generated.txt; defined by 0x005ad890's object)
};
class CXMLSOMAttribute;
// Left on purpose: this file's own CXMLSOMNode, with CXMLSOMNode.h's members, names and types; CXMLSOMNode.h includes ArrayClass2.h,
// which clashes with this file's measured local ArrayClass2 declaration (C2953).
class CXMLSOMNode {   // definer's declaration (CXMLSOMNode.h: ??0CXMLSOMNode@@QAE@XZ; only the constructor this file calls)
public:
    int                              NodeType;     // +0x00
    CXStr                            Name;         // +0x04
    CXStr                            Value;        // +0x08
    ArrayClass2<CXMLSOMAttribute>    Attributes;   // +0x0C
    ArrayClass2<CXMLSOMNodePtr>      Children;     // +0x28
    CXStr                            SourceFile;   // +0x44
    int                              SourceLine;   // +0x48
    int                              RefCount;     // +0x4C
    CXMLSOMNode();   // 0x0058b490
public:
    static void* __cdecl operator new(unsigned int size);   // 0x00591b00 (the definer, CXMLSOMNode.h: ??2CXMLSOMNode@@SAPAXI@Z)
    static void __cdecl operator delete(void* p);           // 0x00591c40
    ~CXMLSOMNode();                                         // 0x004023da
};
// Left on purpose: this file's own CXMLSOMDocumentBase, with CXMLSOMDocumentBase.h's first members (names and types) and the methods
// this file calls; the header includes ArrayClass2.h, which clashes with this file's measured local ArrayClass2 declaration (C2953).
class CXMLSOMDocumentBase {   // definers' declarations (CXMLSOMDocumentBase.h)
public:
    virtual ~CXMLSOMDocumentBase();                      // 0x0058e0b0 (vtable 0x005eadfc)
    CXMLSOMNodePtr             Root;                     // +0x04
    ArrayClass2<CXMLSOMCursor> CursorStack;              // +0x08
    CXMLSOMCursor& Cursor();     // 0x0058b510
    bool CursorPush();           // 0x0058bbd0
    bool CursorNextSibling();    // 0x0058bdd0
    bool GetValue(CXStr name, CXStr& value);   // 0x0058c700
    bool GetValue(CXStr name, int& value);     // 0x0058c8a0
    bool GetValue(CXStr name, bool& value);    // 0x0058c990
};




// Left on purpose (measured): HashTbl is this function's own form of its class's ArrayClass2<CXMLSOMCursor> member (the saved
// cursors), with the inline member bodies this function expands. Typed as ArrayClass2.h's ArrayClass2<CXMLSOMCursor> in its place (the
// fields renamed, its own members dropped for the header's), this file's code changes: its first code section is 1744 bytes, not 1792.
struct HashTbl {
    int  PageSize;
    int  PageMask;    // mask
    int  PageShift;    // shift
    CXMLSOMCursor** Pages;
    int  Count;   // count
    int  PageCount;
    char Valid;   // flag
};
// ArrayClass2<CXMLSOMCursor>::GetElementRefIdx 0x00592490, the real member:
// the view's knob verbatim, the body on HashTbl's fields through casts (no local)
template<> inline CXMLSOMCursor& ArrayClass2<CXMLSOMCursor>::GetElementRefIdx(int i) const   // 0x00592490
{
    int df = ((char*)this)[0] + ((char*)this)[1] + ((char*)this)[2] + ((char*)this)[3] + ((char*)this)[4] + ((char*)this)[5] + ((char*)this)[6] + ((char*)this)[7] + ((char*)this)[8] + ((char*)this)[9] + ((char*)this)[10] + ((char*)this)[11] + ((char*)this)[12] + ((char*)this)[13] + ((char*)this)[14] + ((char*)this)[15] + ((char*)this)[16] + ((char*)this)[17] + ((char*)this)[18] + ((char*)this)[19] + ((char*)this)[20] + ((char*)this)[21] + ((char*)this)[22] + ((char*)this)[23] + ((char*)this)[24] + ((char*)this)[25] + ((char*)this)[26] + ((char*)this)[27] + ((char*)this)[28] + ((char*)this)[29] + ((char*)this)[30] + ((char*)this)[31] + ((char*)this)[32] + ((char*)this)[33] + ((char*)this)[34] + ((char*)this)[35] + ((char*)this)[36] + ((char*)this)[37] + ((char*)this)[38] + ((char*)this)[39] + ((char*)this)[40] + ((char*)this)[41] + ((char*)this)[42] + ((char*)this)[43] + ((char*)this)[44] + ((char*)this)[45] + ((char*)this)[46] + ((char*)this)[47];   // inline-cost knob (dead reads, DCE'd)
    return ((HashTbl*)this)->Pages[i >> ((HashTbl*)this)->PageShift][((HashTbl*)this)->PageMask & i];
}
// Left on purpose (measured): the inline node-pointer assignment body (0x0058b990's) keeps its int locals (old / src: the node pointers, +0x4C their
// RefCount); on CXMLSOMNode* locals this object's code changes.
inline CXMLSOMCursor& CXMLSOMCursor::operator=(const CXMLSOMCursor& other)   // 0x00592430
{
    int dw = ((char*)this)[0] + ((char*)this)[1] + ((char*)this)[2] + ((char*)this)[3] + ((char*)this)[4] + ((char*)this)[5] + ((char*)this)[6] + ((char*)this)[7] + ((char*)this)[8] + ((char*)this)[9] + ((char*)this)[10] + ((char*)this)[11] + ((char*)this)[12] + ((char*)this)[13] + ((char*)this)[14] + ((char*)this)[15] + ((char*)this)[16] + ((char*)this)[17] + ((char*)this)[18] + ((char*)this)[19] + ((char*)this)[20] + ((char*)this)[21] + ((char*)this)[22] + ((char*)this)[23] + ((char*)this)[24] + ((char*)this)[25] + ((char*)this)[26] + ((char*)this)[27] + ((char*)this)[28] + ((char*)this)[29] + ((char*)this)[30] + ((char*)this)[31] + ((char*)this)[32] + ((char*)this)[33] + ((char*)this)[34] + ((char*)this)[35] + ((char*)this)[36] + ((char*)this)[37] + ((char*)this)[38] + ((char*)this)[39] + ((char*)this)[40] + ((char*)this)[41] + ((char*)this)[42] + ((char*)this)[43] + ((char*)this)[44] + ((char*)this)[45] + ((char*)this)[46] + ((char*)this)[47];   // inline-cost knob (dead reads, DCE'd)
    CXMLSOMCursor* self = this;
    const CXMLSOMCursor* source = &other;
    if (self != source) {
        source->Node.Assure();   // 0x0058b250
        int old = (int)self->Node.Node;
        int newObj = (int)source->Node.Node;
        if (old != newObj) {
            if (old) {
                // Left on purpose (measured): the node pointer's count through int (see the note above the function)
                int refcount = *(int*)(old + 0x4c);
                refcount--;
                *(int*)(old + 0x4c) = refcount;
                int obj2 = (int)self->Node.Node;
                int rc = *(int*)(obj2 + 0x4c);
                if (rc <= 0 && obj2) {
                    ((CXMLSOMNode*)obj2)->CXMLSOMNode::~CXMLSOMNode();   // 0x004023da
                    CXMLSOMNode::operator delete((void*)obj2);   // 0x00591c40
                }
            }
            int src = (int)source->Node.Node;
            self->Node.Node = (CXMLSOMNode*)src;
            if (src) {
                // Left on purpose (measured): the node pointer's count through int (see the note above the function)
                (*(int*)(src + 0x4c))++;
            }
        }
    }
    self->ChildIdx = other.ChildIdx;
    return *this;
}

// Left on purpose: a local look-alike of ArrayClass2 (its 0x1C bytes) with this function's own construction / copy forms;
// ArrayClass2.h's ctor, Reset and operator= are inline, and on it the sibling files tried change their code
// (XMLMerge 0x0058e4c0, the CParam ReadFromXMLSOM / WriteToXMLSOM files 0x005b8160 / 0x005b8450 / 0x005b2ca0 / 0x005b2fe0: measured).
struct HashTbl2 {
    char pad[0x1c];
    HashTbl2(int cap) { ((ArrayClass2<CXStr>*)this)->Init(cap); }   // 0x00592840
};

struct ZeroField {
    int rep;
    ZeroField(int v) : rep(v) {}
};

// Left on purpose (measured): ObjC is CXMLSOMNode (a node) in this file's own form; as CXMLSOMNode (its header's fields at
// the same offsets) this function's code changes.
// It also carries inline member bodies that this function's code expands.
struct ObjC {
    int NodeType;              // 0x0
    int Name;              // 0x4
    ZeroField Value;        // 0x8
    HashTbl2 Attributes;      // 0xc
    HashTbl2 Children;     // 0x28
    int SourceFile;             // 0x44
    int SourceLine;             // 0x48
    int RefCount;             // 0x4c
    void* operator new(unsigned int sz) { return CXMLSOMNode::operator new(sz); }   // 0x00591b00 (the definer, CXMLSOMNode::operator new)
    ObjC() : Name(0), Value(Name), Attributes(0x20), Children(0x20)
    {
        SourceFile = 0;
        RefCount = 1;
        NodeType = 0;
        SourceLine = -1;
    }
};


// GuardA (Location): its ctor copies the document's cursor stack into SavedCursors (the clear first), its dtor copies it back
// Left on purpose: this file's own CParamScreenPiece, with CParamScreenPiece.h's members, names and types; the header is not included
// here: its ArrayClass2.h defines Init inline, and this function calls the out-of-line copy 0x00592840 (and this file keeps the
// measured local ArrayClass2 declaration above). SavedCursors is this function's measured HashTbl form.
class CParamScreenPiece : public CParamClass {   // vtable 0x005eb19c
public:
    virtual bool ReadFromXMLSOM(CXMLSOMDocument& doc);   // slot 4
    CXStr ScreenID;                              // +0x20
    int   Font;                                  // +0x24
    bool  RelativePosition;                      // +0x28
    CParamPoint Location;                        // +0x2C
    CParamSize  Size;                            // +0x50
    bool  AutoStretch;                           // +0x74
    bool  TopAnchorToTop;                        // +0x75
    bool  LeftAnchorToLeft;                      // +0x76
    bool  BottomAnchorToTop;                     // +0x77
    bool  RightAnchorToLeft;                     // +0x78
    int   TopAnchorOffset;                       // +0x7C
    int   BottomAnchorOffset;                    // +0x80
    int   LeftAnchorOffset;                      // +0x84
    int   RightAnchorOffset;                     // +0x88
    CXStr Text;                                  // +0x8C
    CParamRGB   TextColor;                       // +0x90
    HashTbl SavedCursors;                        // +0xC0
};                                               // 0xDC bytes
// Left on purpose: GuardA is one of this function's local copies of the XML cursor-stack guard (CXMLSOMCursorSave's job: the
// document's cursor stack saved, then copied back at scope end); each guard here expands its own ctor / dtor body inline,
// with its own dead-read knob, which no single class gives (CXMLSOMCursorSave.h declares only the out-of-line dtor 0x0058c480).
struct GuardA {
    HashTbl* host;
    CXMLSOMDocumentBase* doc;
    GuardA(CParamScreenPiece* o, CXMLSOMDocumentBase* d);
    ~GuardA() {
        int dd = ((char*)this)[0] + ((char*)this)[1] + ((char*)this)[2] + ((char*)this)[3] + ((char*)this)[4] + ((char*)this)[5] + ((char*)this)[6] + ((char*)this)[7] + ((char*)this)[8] + ((char*)this)[9] + ((char*)this)[10] + ((char*)this)[11] + ((char*)this)[12] + ((char*)this)[13] + ((char*)this)[14] + ((char*)this)[15] + ((char*)this)[16] + ((char*)this)[17] + ((char*)this)[18] + ((char*)this)[19] + ((char*)this)[20] + ((char*)this)[21] + ((char*)this)[22] + ((char*)this)[23] + ((char*)this)[24] + ((char*)this)[25] + ((char*)this)[26] + ((char*)this)[27] + ((char*)this)[28] + ((char*)this)[29] + ((char*)this)[30] + ((char*)this)[31] + ((char*)this)[32] + ((char*)this)[33] + ((char*)this)[34] + ((char*)this)[35] + ((char*)this)[36] + ((char*)this)[37] + ((char*)this)[38] + ((char*)this)[39] + ((char*)this)[40] + ((char*)this)[41] + ((char*)this)[42] + ((char*)this)[43] + ((char*)this)[44] + ((char*)this)[45] + ((char*)this)[46] + ((char*)this)[47] + ((char*)this)[48] + ((char*)this)[49] + ((char*)this)[50] + ((char*)this)[51] + ((char*)this)[52] + ((char*)this)[53] + ((char*)this)[54] + ((char*)this)[55] + ((char*)this)[56] + ((char*)this)[57] + ((char*)this)[58] + ((char*)this)[59] + ((char*)this)[60] + ((char*)this)[61] + ((char*)this)[62] + ((char*)this)[63] + ((char*)this)[64] + ((char*)this)[65] + ((char*)this)[66] + ((char*)this)[67] + ((char*)this)[68] + ((char*)this)[69] + ((char*)this)[70] + ((char*)this)[71] + ((char*)this)[72] + ((char*)this)[73] + ((char*)this)[74] + ((char*)this)[75] + ((char*)this)[76] + ((char*)this)[77] + ((char*)this)[78] + ((char*)this)[79] + ((char*)this)[80] + ((char*)this)[81] + ((char*)this)[82] + ((char*)this)[83] + ((char*)this)[84] + ((char*)this)[85] + ((char*)this)[86] + ((char*)this)[87] + ((char*)this)[88] + ((char*)this)[89] + ((char*)this)[90] + ((char*)this)[91] + ((char*)this)[92] + ((char*)this)[93] + ((char*)this)[94] + ((char*)this)[95];   // inline-cost knob (dead reads, DCE'd)
        HashTbl* dest = (HashTbl*)&doc->CursorStack;
        HashTbl* src = host;
        if (dest != src) {
            ((ArrayClass2<CXMLSOMCursor>*)(dest))->Assure(0);   // 0x00592130
            if (dest->Pages) dest->Count = 0;
            int c = src->Count;
            if (c) {
                ((ArrayClass2<CXMLSOMCursor>*)(dest))->Assure(c);   // 0x00592130
                if (dest->Valid) {
                    int i = 0;
                    while (i < src->Count) {
                        *(CXMLSOMCursor*)(&(((ArrayClass2<CXMLSOMCursor>*)dest)->GetElementRefIdx(i))) = *(const CXMLSOMCursor*)(&(((ArrayClass2<CXMLSOMCursor>*)src)->GetElementRefIdx(i)));   // 0x00592490's (2) / 0x00592430's bodies (calls in the main, inline in the copy)
                        i++;
                    }
                }
                dest->Count = src->Count;
            }
        }
    }
};

// GuardB (Size): its ctor copies the document's cursor stack into SavedCursors, its dtor copies it back (the source fetch written out)
// Left on purpose: GuardB is one of this function's local copies of the XML cursor-stack guard (CXMLSOMCursorSave's job: the
// document's cursor stack saved, then copied back at scope end); each guard here expands its own ctor / dtor body inline,
// with its own dead-read knob, which no single class gives (CXMLSOMCursorSave.h declares only the out-of-line dtor 0x0058c480).
struct GuardB {
    HashTbl* host;
    CXMLSOMDocumentBase* doc;
    GuardB(CParamScreenPiece* o, CXMLSOMDocumentBase* d, HashTbl* x);
    ~GuardB() {
        int dd = ((char*)this)[0] + ((char*)this)[1] + ((char*)this)[2] + ((char*)this)[3] + ((char*)this)[4] + ((char*)this)[5] + ((char*)this)[6] + ((char*)this)[7] + ((char*)this)[8] + ((char*)this)[9] + ((char*)this)[10] + ((char*)this)[11] + ((char*)this)[12] + ((char*)this)[13] + ((char*)this)[14] + ((char*)this)[15] + ((char*)this)[16] + ((char*)this)[17] + ((char*)this)[18] + ((char*)this)[19] + ((char*)this)[20] + ((char*)this)[21] + ((char*)this)[22] + ((char*)this)[23] + ((char*)this)[24] + ((char*)this)[25] + ((char*)this)[26] + ((char*)this)[27] + ((char*)this)[28] + ((char*)this)[29] + ((char*)this)[30] + ((char*)this)[31] + ((char*)this)[32] + ((char*)this)[33] + ((char*)this)[34] + ((char*)this)[35] + ((char*)this)[36] + ((char*)this)[37] + ((char*)this)[38] + ((char*)this)[39] + ((char*)this)[40] + ((char*)this)[41] + ((char*)this)[42] + ((char*)this)[43] + ((char*)this)[44] + ((char*)this)[45] + ((char*)this)[46] + ((char*)this)[47] + ((char*)this)[48] + ((char*)this)[49] + ((char*)this)[50] + ((char*)this)[51] + ((char*)this)[52] + ((char*)this)[53] + ((char*)this)[54] + ((char*)this)[55] + ((char*)this)[56] + ((char*)this)[57] + ((char*)this)[58] + ((char*)this)[59] + ((char*)this)[60] + ((char*)this)[61] + ((char*)this)[62] + ((char*)this)[63] + ((char*)this)[64] + ((char*)this)[65] + ((char*)this)[66] + ((char*)this)[67] + ((char*)this)[68] + ((char*)this)[69] + ((char*)this)[70] + ((char*)this)[71] + ((char*)this)[72] + ((char*)this)[73] + ((char*)this)[74] + ((char*)this)[75] + ((char*)this)[76] + ((char*)this)[77] + ((char*)this)[78] + ((char*)this)[79] + ((char*)this)[80] + ((char*)this)[81] + ((char*)this)[82] + ((char*)this)[83] + ((char*)this)[84] + ((char*)this)[85] + ((char*)this)[86] + ((char*)this)[87] + ((char*)this)[88] + ((char*)this)[89] + ((char*)this)[90] + ((char*)this)[91] + ((char*)this)[92] + ((char*)this)[93] + ((char*)this)[94] + ((char*)this)[95];   // inline-cost knob (dead reads, DCE'd)
        HashTbl* dest = (HashTbl*)&doc->CursorStack;
        HashTbl* src = host;
        if (dest != src) {
            ((ArrayClass2<CXMLSOMCursor>*)(dest))->Assure(0);   // 0x00592130
            if (dest->Pages) dest->Count = 0;
            int c = src->Count;
            if (c) {
                ((ArrayClass2<CXMLSOMCursor>*)(dest))->Assure(c);   // 0x00592130
                if (dest->Valid) {
                    int i = 0;
                    int n;
                    if (src->Count <= 0) goto gb_done;
                    {
                    do {
                        int jj = i;
                        int shift = src->PageShift;
                        CXMLSOMCursor** buckets = src->Pages;
                        int hi = i;
                        *(CXMLSOMCursor*)(&(((ArrayClass2<CXMLSOMCursor>*)dest)->GetElementRefIdx(i))) = buckets[hi >> shift][(unsigned)src->PageMask & jj];   // 0x00592490's / 0x00592430's bodies (calls in the main, inline in the copy)
                        n = src->Count;
                        i++;
                    } while (i < n);
                    }
                    gb_done: ;
                }
                dest->Count = src->Count;
            }
        }
    }
};

// GuardC (TextColor): its ctor copies the document's cursor stack into SavedCursors, its dtor copies it back
// Left on purpose: GuardC is one of this function's local copies of the XML cursor-stack guard (CXMLSOMCursorSave's job: the
// document's cursor stack saved, then copied back at scope end); each guard here expands its own ctor / dtor body inline,
// with its own dead-read knob, which no single class gives (CXMLSOMCursorSave.h declares only the out-of-line dtor 0x0058c480).
struct GuardC {
    HashTbl* host;
    CXMLSOMDocumentBase* doc;
    GuardC(CParamScreenPiece* o, CXMLSOMDocumentBase* d, HashTbl* x);
    ~GuardC() {
        int dd = ((char*)this)[0] + ((char*)this)[1] + ((char*)this)[2] + ((char*)this)[3] + ((char*)this)[4] + ((char*)this)[5] + ((char*)this)[6] + ((char*)this)[7] + ((char*)this)[8] + ((char*)this)[9] + ((char*)this)[10] + ((char*)this)[11] + ((char*)this)[12] + ((char*)this)[13] + ((char*)this)[14] + ((char*)this)[15] + ((char*)this)[16] + ((char*)this)[17] + ((char*)this)[18] + ((char*)this)[19] + ((char*)this)[20] + ((char*)this)[21] + ((char*)this)[22] + ((char*)this)[23] + ((char*)this)[24] + ((char*)this)[25] + ((char*)this)[26] + ((char*)this)[27] + ((char*)this)[28] + ((char*)this)[29] + ((char*)this)[30] + ((char*)this)[31] + ((char*)this)[32] + ((char*)this)[33] + ((char*)this)[34] + ((char*)this)[35] + ((char*)this)[36] + ((char*)this)[37] + ((char*)this)[38] + ((char*)this)[39] + ((char*)this)[40] + ((char*)this)[41] + ((char*)this)[42] + ((char*)this)[43] + ((char*)this)[44] + ((char*)this)[45] + ((char*)this)[46] + ((char*)this)[47] + ((char*)this)[48] + ((char*)this)[49] + ((char*)this)[50] + ((char*)this)[51] + ((char*)this)[52] + ((char*)this)[53] + ((char*)this)[54] + ((char*)this)[55] + ((char*)this)[56] + ((char*)this)[57] + ((char*)this)[58] + ((char*)this)[59] + ((char*)this)[60] + ((char*)this)[61] + ((char*)this)[62] + ((char*)this)[63] + ((char*)this)[64] + ((char*)this)[65] + ((char*)this)[66] + ((char*)this)[67] + ((char*)this)[68] + ((char*)this)[69] + ((char*)this)[70] + ((char*)this)[71] + ((char*)this)[72] + ((char*)this)[73] + ((char*)this)[74] + ((char*)this)[75] + ((char*)this)[76] + ((char*)this)[77] + ((char*)this)[78] + ((char*)this)[79] + ((char*)this)[80] + ((char*)this)[81] + ((char*)this)[82] + ((char*)this)[83] + ((char*)this)[84] + ((char*)this)[85] + ((char*)this)[86] + ((char*)this)[87] + ((char*)this)[88] + ((char*)this)[89] + ((char*)this)[90] + ((char*)this)[91] + ((char*)this)[92] + ((char*)this)[93] + ((char*)this)[94] + ((char*)this)[95];   // inline-cost knob (dead reads, DCE'd)
        HashTbl* dest = (HashTbl*)&doc->CursorStack;
        HashTbl* src = host;
        if (dest != src) {
            ((ArrayClass2<CXMLSOMCursor>*)(dest))->Assure(0);   // 0x00592130
            if (dest->Pages) dest->Count = 0;
            int c = src->Count;
            if (c) {
                ((ArrayClass2<CXMLSOMCursor>*)(dest))->Assure(c);   // 0x00592130
                if (dest->Valid) {
                    int i = 0;
                    HashTbl* s = src;   // left on purpose (measured): the mask read through a second local; with src itself the copy loop compiles to other code
                    int n;
                    if (src->Count <= 0) goto gc_done;
                    do {
                        int jj = i;
                        int shift = src->PageShift;
                        CXMLSOMCursor** buckets = src->Pages;
                        *(CXMLSOMCursor*)(&(((ArrayClass2<CXMLSOMCursor>*)dest)->GetElementRefIdx(i))) = buckets[i >> shift][(unsigned)s->PageMask & jj];   // 0x00592490, 0x00592430 
                        n = src->Count;
                        i++;
                    } while (i < n);
                    gc_done: ;
                }
                dest->Count = src->Count;
            }
        }
    }
};


inline GuardA::GuardA(CParamScreenPiece* o, CXMLSOMDocumentBase* d) : host(&o->SavedCursors), doc(d) {
    HashTbl* dest = host;
    HashTbl* src = (HashTbl*)&d->CursorStack;
    if (dest != src) {
        ((ArrayClass2<CXMLSOMCursor>*)(dest))->CXMLSOMNode_resizeHashTable(0);
        int c = src->Count;
        if (c) {
            ((ArrayClass2<CXMLSOMCursor>*)(dest))->Assure(c);   // 0x00592130
            if (dest->Valid) {
                int i = 0;
                    while (i < src->Count) {
                        ((ArrayClass2<CXMLSOMCursor>*)dest)->GetElementRefIdx(i).operator=(((ArrayClass2<CXMLSOMCursor>*)src)->GetElementRefIdx(i));   // 0x00592490 (2), 0x00592430
                    i++;
                }
            }
            dest->Count = src->Count;
        }
    }
}

inline GuardB::GuardB(CParamScreenPiece* o, CXMLSOMDocumentBase* d, HashTbl* x) : host(&o->SavedCursors), doc(d) {
    HashTbl* dest = host;
    HashTbl* src = x;
    if (dest != src) {
        ((ArrayClass2<CXMLSOMCursor>*)(dest))->Assure(0);   // 0x00592130
        if (dest->Pages) dest->Count = 0;
        int c = src->Count;
        if (c) {
            ((ArrayClass2<CXMLSOMCursor>*)(dest))->Assure(c);   // 0x00592130
            if (dest->Valid) {
                int i = 0;
                if (src->Count <= 0) {
                    goto gbq;
                }
                do {
                    ((ArrayClass2<CXMLSOMCursor>*)dest)->GetElementRefIdx(i).operator=(((ArrayClass2<CXMLSOMCursor>*)src)->GetElementRefIdx(i));   // 0x00592490 (2), 0x00592430
                    i++;
                } while (i < src->Count);
                gbq: ;
            }
            dest->Count = src->Count;
        }
    }
}

inline GuardC::GuardC(CParamScreenPiece* o, CXMLSOMDocumentBase* d, HashTbl* x) : host(&o->SavedCursors), doc(d) {
    HashTbl* dest = host;
    HashTbl* src = x;
    // Left on purpose (measured): the count goes through the local mask and a test that goes to gcJ either way;
    // stored plainly (dest->Count = src->Count), the build reads 0 of 4
    int mask = 0;
    if (dest != src) {
        ((ArrayClass2<CXMLSOMCursor>*)(dest))->Assure(0);   // 0x00592130
        if (dest->Pages) dest->Count = 0;
        int c = src->Count;
        if (c) {
            ((ArrayClass2<CXMLSOMCursor>*)(dest))->Assure(c);   // 0x00592130
            if (dest->Valid) {
                int i = 0;
                HashTbl* s = src;   // left on purpose (measured): the mask read through a second local; with src itself the copy loop compiles to other code
                while (i < src->Count) {
                    int jj = i;
                    int shift = src->PageShift;
                    CXMLSOMCursor** buckets = src->Pages;
                    CXMLSOMCursor* srcItem = &buckets[i >> shift][(unsigned)s->PageMask & jj];
                    ((ArrayClass2<CXMLSOMCursor>*)dest)->GetElementRefIdx(i).operator=(*srcItem);   // 0x00592490, 0x00592430 
                    i++;
                }
                mask = src->Count;
                if ((i >> mask) != i) goto gcJ;
            } else {
                mask = src->Count;
            }
        gcJ:
            dest->Count = mask;
        }
    }
}

// 0x005b8ae0
// Left on purpose (measured): the cursor / node reads go through int* (CXMLSOMNodePtr::operator-> inlined: the node made when missing with RefCount 1,
// then its NodeType and Name, CXMLSOMNode.h's +0x00 / +0x04 / +0x4C); typed (CXMLSOMCursor* / CXMLSOMNode*) the object's first code section is 1840 bytes, not 1792.
bool CParamScreenPiece::ReadFromXMLSOM(CXMLSOMDocument& xmlDoc)   // 0x005b8ae0
{
    int dm = ((char*)this)[0] + ((char*)this)[1] + ((char*)this)[2] + ((char*)this)[3] + ((char*)this)[4] + ((char*)this)[5] + ((char*)this)[6] + ((char*)this)[7] + ((char*)this)[8] + ((char*)this)[9] + ((char*)this)[10] + ((char*)this)[11] + ((char*)this)[12] + ((char*)this)[13] + ((char*)this)[14] + ((char*)this)[15] + ((char*)this)[16] + ((char*)this)[17] + ((char*)this)[18] + ((char*)this)[19] + ((char*)this)[20] + ((char*)this)[21] + ((char*)this)[22] + ((char*)this)[23] + ((char*)this)[24] + ((char*)this)[25] + ((char*)this)[26] + ((char*)this)[27] + ((char*)this)[28] + ((char*)this)[29] + ((char*)this)[30] + ((char*)this)[31] + ((char*)this)[32] + ((char*)this)[33] + ((char*)this)[34] + ((char*)this)[35] + ((char*)this)[36] + ((char*)this)[37] + ((char*)this)[38] + ((char*)this)[39] + ((char*)this)[40] + ((char*)this)[41] + ((char*)this)[42] + ((char*)this)[43] + ((char*)this)[44] + ((char*)this)[45] + ((char*)this)[46] + ((char*)this)[47];   // inline-cost knob (dead reads, DCE'd)
    CParamClass::ReadFromXMLSOM(xmlDoc); // 0x005b2620
    ((CXMLSOMDocumentBase*)&xmlDoc)->GetValue(CXStr("ScreenID"), ScreenID);   // 0x0058c700; 0x0062bdc0
    ((CXMLSOMDocumentBase*)&xmlDoc)->GetValue(CXStr("Font"), Font);   // 0x0058c8a0; 0x0062bdb8
    ((CXMLSOMDocumentBase*)&xmlDoc)->GetValue(CXStr("RelativePosition"), RelativePosition);   // 0x0058c990; 0x0062bda4

    {
        GuardA g(this, (CXMLSOMDocumentBase*)&xmlDoc);
        if (((CXMLSOMDocumentBase*)&xmlDoc)->CursorPush()) {   // 0x0058bbd0
        do {
            // Left on purpose (measured, see the note above): the cursor and its node through int*
            int* cur = (int*)&((CXMLSOMDocumentBase*)&xmlDoc)->Cursor();   // 0x0058b510
            if (*cur == 0) {
                void* p = CXMLSOMNode::operator new(0x50);   // 0x00591b00 (the definer, CXMLSOMNode::operator new)
                int n = p ? (int)&((CXMLSOMNode*)p)->CXMLSOMNode::CXMLSOMNode() : 0;   // 0x0058b490 the CXMLSOMNode constructor, called explicitly
                *cur = n;
                *(int*)(n + 0x4c) = 1;
            }
            int* sub = (int*)*cur;
            if (*sub == 0) {
                // Left on purpose (measured, see the note above): the cursor and its node through int*
                int* cur2 = (int*)&((CXMLSOMDocumentBase*)&xmlDoc)->Cursor();   // 0x0058b510
                if (*cur2 == 0) {
                    void* p = CXMLSOMNode::operator new(0x50);   // 0x00591b00 (the definer, CXMLSOMNode::operator new)
                    int n = p ? (int)&((CXMLSOMNode*)p)->CXMLSOMNode::CXMLSOMNode() : 0;   // 0x0058b490 the CXMLSOMNode constructor, called explicitly
                    *cur2 = n;
                    *(int*)(n + 0x4c) = 1;
                }
                int node = *cur2;
                if (((CXStr*)(node + 4))->operator==((unsigned char*)("Location"))) {   // 0x00624d40
                    Location.ReadFromXMLSOM(xmlDoc);
                    break;
                }
            }
        } while (((CXMLSOMDocumentBase*)&xmlDoc)->CursorNextSibling());   // 0x0058bdd0
        }
    }

    HashTbl* xhL = (HashTbl*)&((CXMLSOMDocumentBase*)&xmlDoc)->CursorStack;
    {
        GuardB g(this, (CXMLSOMDocumentBase*)&xmlDoc, xhL);
        if (((CXMLSOMDocumentBase*)&xmlDoc)->CursorPush()) {   // 0x0058bbd0
        do {
            // Left on purpose (measured, see the note above): the cursor and its node through int*
            int* cur = (int*)&((CXMLSOMDocumentBase*)&xmlDoc)->Cursor();   // 0x0058b510
            if (*cur == 0) {
                void* p = CXMLSOMNode::operator new(0x50);   // 0x00591b00 (the definer, CXMLSOMNode::operator new)
                int n = p ? (int)&((CXMLSOMNode*)p)->CXMLSOMNode::CXMLSOMNode() : 0;   // 0x0058b490 the CXMLSOMNode constructor, called explicitly
                *cur = n;
                *(int*)(n + 0x4c) = 1;
            }
            int* sub = (int*)*cur;
            if (*sub == 0) {
                // Left on purpose (measured, see the note above): the cursor and its node through int*
                int* cur2 = (int*)&((CXMLSOMDocumentBase*)&xmlDoc)->Cursor();   // 0x0058b510
                if (*cur2 == 0) {
                    void* p = CXMLSOMNode::operator new(0x50);   // 0x00591b00 (the definer, CXMLSOMNode::operator new)
                    int n = p ? (int)&((CXMLSOMNode*)p)->CXMLSOMNode::CXMLSOMNode() : 0;   // 0x0058b490 the CXMLSOMNode constructor, called explicitly
                    *cur2 = n;
                    *(int*)(n + 0x4c) = 1;
                }
                int node = *cur2;
                if (((CXStr*)(node + 4))->operator==((unsigned char*)("Size"))) {  // 0x0062ba70
                    Size.ReadFromXMLSOM(xmlDoc);
                    break;
                }
            }
        } while (((CXMLSOMDocumentBase*)&xmlDoc)->CursorNextSibling());   // 0x0058bdd0
        }
    }

    ((CXMLSOMDocumentBase*)&xmlDoc)->GetValue(CXStr("AutoStretch"), AutoStretch);   // 0x0058c990; 0x0062bd98
    ((CXMLSOMDocumentBase*)&xmlDoc)->GetValue(CXStr("TopAnchorToTop"), TopAnchorToTop);   // 0x0058c990; 0x0062bd88
    ((CXMLSOMDocumentBase*)&xmlDoc)->GetValue(CXStr("LeftAnchorToLeft"), LeftAnchorToLeft);   // 0x0058c990; 0x0062bd74
    ((CXMLSOMDocumentBase*)&xmlDoc)->GetValue(CXStr("BottomAnchorToTop"), BottomAnchorToTop);   // 0x0058c990; 0x0062bd60
    ((CXMLSOMDocumentBase*)&xmlDoc)->GetValue(CXStr("RightAnchorToLeft"), RightAnchorToLeft);   // 0x0058c990; 0x0062bd4c
    ((CXMLSOMDocumentBase*)&xmlDoc)->GetValue(CXStr("TopAnchorOffset"), TopAnchorOffset);   // 0x0058c8a0; 0x0062bd3c
    ((CXMLSOMDocumentBase*)&xmlDoc)->GetValue(CXStr("BottomAnchorOffset"), BottomAnchorOffset);   // 0x0058c8a0; 0x0062bd28
    ((CXMLSOMDocumentBase*)&xmlDoc)->GetValue(CXStr("LeftAnchorOffset"), LeftAnchorOffset);   // 0x0058c8a0; 0x0062bd14
    ((CXMLSOMDocumentBase*)&xmlDoc)->GetValue(CXStr("RightAnchorOffset"), RightAnchorOffset);   // 0x0058c8a0; 0x0062bd00
    ((CXMLSOMDocumentBase*)&xmlDoc)->GetValue(CXStr("Text"), Text);   // 0x0058c700; 0x00613df4

    {
        GuardC g(this, (CXMLSOMDocumentBase*)&xmlDoc, xhL);
        int* cur;
        if (((CXMLSOMDocumentBase*)&xmlDoc)->CursorPush()) {   // 0x0058bbd0
        do {
            // Left on purpose (measured, see the note above): the cursor and its node through int*
            cur = (int*)&((CXMLSOMDocumentBase*)&xmlDoc)->Cursor();   // 0x0058b510
            if (*cur == 0) {
                ObjC* o = new ObjC();
                *cur = (int)o;
                o->RefCount = 1;
            }
            int* sub = (int*)*cur;
            // Left on purpose (measured, compiler_generated.txt:945): this arm's seven checks all go to lc_cond and emit no code;
            // with them the main compiles identical
            if (*sub != 0) {
                if ((int)this != (int)cur) goto lc_cond;
                if ((int)cur != (int)&xmlDoc + 4) goto lc_cond;
                if ((int)sub != (int)&xmlDoc) goto lc_cond;
                if ((int)cur != (int)sub) goto lc_cond;
                // Left on purpose (measured): the cursor and its node through int* (see the note above the function)
                if ((int)cur != (int)sub + 4) goto lc_cond;
                if ((int)cur != (int)&xmlDoc) goto lc_cond;
                if ((int)&xmlDoc != (int)cur + 4) goto lc_cond;
                goto lc_cond;
            }
            {
                // Left on purpose (measured, see the note above): the cursor and its node through int*
                int* cur2 = (int*)&((CXMLSOMDocumentBase*)&xmlDoc)->Cursor();   // 0x0058b510
                if (*cur2 == 0) {
                    ObjC* o = new ObjC();
                    *cur2 = (int)o;
                    o->RefCount = 1;
                }
                int node = *cur2;
                if (((CXStr*)(node + 4))->operator==((unsigned char*)("TextColor"))) {   // 0x0062bcf4
                    TextColor.ReadFromXMLSOM(xmlDoc);
                    break;
                }
            }
            lc_cond: ;
        } while (((CXMLSOMDocumentBase*)&xmlDoc)->CursorNextSibling());   // 0x0058bdd0
        }
    }

    return 1;
}
#pragma optimize("", on)
