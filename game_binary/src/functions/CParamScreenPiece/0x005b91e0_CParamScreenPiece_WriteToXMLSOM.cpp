class CXMLSOMDocument;   // the virtual document parameter (CXMLData.h)
#include "CXMLSOMDocumentBase.h"
#include "CParamClass.h"
#include "CParamScreenPiece.h"   // this class (its SavedCursors for the guards)
// 0x005b91e0 CParamScreenPiece::WriteToXMLSOM (Mac, MMOBUGS EQClasses.h:3362): CParamClass's part (0x005b2660); ScreenID, Font,
// RelativePosition (CXMLSOMDocumentBase::SetValue 0x0058d0e0 / 0x0058d2b0 / 0x0058d370); a new "Location" and a new "Size" child
// node, each written by its member (the document's cursor stack saved in SavedCursors around each); AutoStretch, the four anchor
// flags and offsets, Text; then a new "TextColor" child; returns true
#include "Interlocked.h"



#pragma optimize("t", on)

#include "CXStr.h"

#include "CXMLSOMNode.h"   // the real class

// Left on purpose (measured): RefEntry is CXMLSOMCursor (a cursor (the node pointer + the child index)) in this file's own form; as CXMLSOMCursor (its header's fields at
// the same offsets) the file does not compile (C2039: 'CursorAssign' : is not a member of 'CXMLSOMCursor').
// It also carries inline member bodies (with their dead-read knobs) that this function's code expands.
struct RefEntry {   // the 8-byte element (CXMLSOMCursor: the node pointer + the index)
    int Node;
    int ChildIdx;
    RefEntry& CursorAssign(const RefEntry& other)   // 0x00592430's body for ~HashGuardC's array-assign chain only: knob-free, always
    {                                               // inlined there (never emitted, so no look-alike symbol)
        *(CXMLSOMNodePtr*)this = *(const CXMLSOMNodePtr*)&other;   // 0x0058b990
        ChildIdx = other.ChildIdx;
        return *this;
    }
};
// CXMLSOMCursor::operator= 0x00592430 under its real name: inline with the by-pointer view's knob; this file's out-of-line copy is
// ??4CXMLSOMCursor (pick-any)
inline CXMLSOMCursor& CXMLSOMCursor::operator=(const CXMLSOMCursor& other)   // 0x00592430
{
    int du = ((char*)this)[0] + ((char*)this)[1] + ((char*)this)[2] + ((char*)this)[3] + ((char*)this)[4] + ((char*)this)[5] + ((char*)this)[6] + ((char*)this)[7] + ((char*)this)[8] + ((char*)this)[9] + ((char*)this)[10] + ((char*)this)[11] + ((char*)this)[12] + ((char*)this)[13] + ((char*)this)[14] + ((char*)this)[15] + ((char*)this)[16] + ((char*)this)[17] + ((char*)this)[18] + ((char*)this)[19] + ((char*)this)[20] + ((char*)this)[21] + ((char*)this)[22] + ((char*)this)[23];   // inline-cost knob (dead reads, DCE'd)
    Node = other.Node;   // 0x0058b990
    ChildIdx = other.ChildIdx;
    return *this;
}
// ~HashGuardC = Hash::operator= (0x00592040's body) -> RefEntry::CursorAssign (0x00592430's body) ->
// CXMLSOMNodePtr::operator= 0x0058b990, all inline: the out-of-line ~HashGuardC
// inlines all three (the binary's 0x005b2ef0); in the main's expansion the knob below makes the last one a call
// (0x0058b990), as the original's. (HashGuardA / HashGuardB keep their hand forms.)
inline CXMLSOMNodePtr& CXMLSOMNodePtr::operator=(const CXMLSOMNodePtr& other)   // 0x0058b990 (the real member, file-local inline)
{
    CXMLSOMNodePtr* self = this;
    const CXMLSOMNodePtr* source = &other;
    if (self != source) {
        source->Assure();   // 0x0058b250
        CXMLSOMNode* old = self->Node;
        CXMLSOMNode* newObj = source->Node;
        if (old != newObj) {
            if (old) {
                int refcount = old->RefCount;
                refcount--;
                old->RefCount = refcount;
                CXMLSOMNode* obj2 = self->Node;
                int rc = obj2->RefCount;
                if (rc <= 0 && obj2) {
                    obj2->CXMLSOMNode::~CXMLSOMNode();   // 0x004023da
                    CXMLSOMNode::operator delete(obj2);   // 0x00591c40
                }
            }
            CXMLSOMNode* src = source->Node;
            self->Node = src;
            if (src) {
                src->RefCount++;
            }
        }
    }
    return *this;
}

// Left on purpose (measured): Hash is this function's own form of its class's ArrayClass2<CXMLSOMCursor> member (the saved
// cursors), with the inline member bodies this function expands. Typed on ArrayClass2.h's template in its place (the element type kept, the
// fields renamed, its own members dropped for the header's), this file's code changes: its first code section is 1696 bytes, not 1680.
struct Hash {
    int PageSize;
    unsigned int PageMask;   // +4
    int PageShift;       // +8
    CXMLSOMCursor** Pages;   // +0xc
    int Count;       // +0x10
    int PageCount;
    char Valid;       // +0x18
    inline int* GetElementRefIdx(int idx) const   // 0x00592490; the same body, const (~HashGuardA's source fetch; its own knob): a call in the main's ~HashGuardA site, inline in its copy
    {
        int ds = ((const char*)this)[0] + ((const char*)this)[1] + ((const char*)this)[2] + ((const char*)this)[3] + ((const char*)this)[4] + ((const char*)this)[5] + ((const char*)this)[6] + ((const char*)this)[7] + ((const char*)this)[8] + ((const char*)this)[9] + ((const char*)this)[10] + ((const char*)this)[11] + ((const char*)this)[12] + ((const char*)this)[13] + ((const char*)this)[14] + ((const char*)this)[15] + ((const char*)this)[16] + ((const char*)this)[17] + ((const char*)this)[18] + ((const char*)this)[19] + ((const char*)this)[20] + ((const char*)this)[21] + ((const char*)this)[22] + ((const char*)this)[23] + ((const char*)this)[24] + ((const char*)this)[25] + ((const char*)this)[26] + ((const char*)this)[27] + ((const char*)this)[28] + ((const char*)this)[29] + ((const char*)this)[30] + ((const char*)this)[31];   // inline-cost knob (dead reads, DCE'd): see the plain fetch's
        return (int*)&Pages[idx >> PageShift][PageMask & idx];
    }
    Hash& operator=(const Hash& other);   // 0x00592040's body (ArrayClass2<CXMLSOMCursor>::operator=), inline below
};
// ArrayClass2<CXMLSOMCursor>::GetElementRefIdx 0x00592490 under its real name, the view's body and knob as a file-local specialization (direct casts,
// no local), so this file's out-of-line copy is 0x00592490's ?GetElementRefIdx@?$ArrayClass2@VCXMLSOMCursor@@@@QBEAAVCXMLSOMCursor@@H@Z; the
// look-alike above keeps its stand-in name (the measured note above)
template<> inline CXMLSOMCursor& ArrayClass2<CXMLSOMCursor>::GetElementRefIdx(int idx) const   // 0x00592490
{
    int df = ((const char*)this)[0] + ((const char*)this)[1] + ((const char*)this)[2] + ((const char*)this)[3] + ((const char*)this)[4] + ((const char*)this)[5] + ((const char*)this)[6] + ((const char*)this)[7] + ((const char*)this)[8] + ((const char*)this)[9] + ((const char*)this)[10] + ((const char*)this)[11] + ((const char*)this)[12] + ((const char*)this)[13] + ((const char*)this)[14] + ((const char*)this)[15] + ((const char*)this)[16] + ((const char*)this)[17] + ((const char*)this)[18] + ((const char*)this)[19] + ((const char*)this)[20] + ((const char*)this)[21] + ((const char*)this)[22] + ((const char*)this)[23] + ((const char*)this)[24] + ((const char*)this)[25] + ((const char*)this)[26] + ((const char*)this)[27] + ((const char*)this)[28] + ((const char*)this)[29] + ((const char*)this)[30] + ((const char*)this)[31];   // inline-cost knob (dead reads, DCE'd): measured: with the fetch 32, the const fetch 32, the pointer cursor 24 and ~HashGuardA's 64, the main calls both fetches and the cursor assign at its ~HashGuardA site and the fetch and the cursor assign at its ~HashGuardB site, as the original, while each out-of-line copy (0x005b2ef0) inlines them; ~HashGuardA's own knob raises its copy's inline room (a function's room grows with its own body) and drains the main, which Element()'s 32 and HashInit's 16 (were 64 / 24) give back
    return ((Hash*)this)->Pages[idx >> ((Hash*)this)->PageShift][((Hash*)this)->PageMask & idx];
}

inline Hash& Hash::operator=(const Hash& other)   // 0x00592040's body
{
    Hash* dst = this;
    Hash* src = (Hash*)&other;
    if (dst != src) {
        ((ArrayClass2<CXMLSOMCursor>*)(dst))->Assure(0);   // 0x00592130
        if (dst->Pages != 0) dst->Count = 0;
        if (src->Count != 0) {
            ((ArrayClass2<CXMLSOMCursor>*)(dst))->Assure(src->Count);   // 0x00592130
            if (dst->Valid && src->Count > 0) {
                int i = 0;
                do {
                    RefEntry* srcEl = (RefEntry*)&src->Pages[i >> src->PageShift][src->PageMask & i];   // (through Hash: the second view HashSrc gave the same code)
                    RefEntry* dstEl = (RefEntry*)&dst->Pages[i >> dst->PageShift][dst->PageMask & i];
                    dstEl->CursorAssign(*srcEl);   // 0x00592430
                    i++;
                } while (i < src->Count);
            }
            dst->Count = src->Count;
        }
    }
    return *this;
}

// Left on purpose (measured): HashInit is this function's own form of its class's ArrayClass2<CXMLSOMCursor> member (the saved
// cursors), with the inline member bodies this function expands. Typed on ArrayClass2.h's template in its place (the element type kept, the
// fields renamed, its own members dropped for the header's), this file's code changes: its first code section is 1728 bytes, not 1680.
struct HashInit {
    char pad[0x1c];
    HashInit(int cap) { int dsum = ((char*)this)[0] + ((char*)this)[1] + ((char*)this)[2] + ((char*)this)[3] + ((char*)this)[4] + ((char*)this)[5] + ((char*)this)[6] + ((char*)this)[7] + ((char*)this)[8] + ((char*)this)[9] + ((char*)this)[10] + ((char*)this)[11]; ((ArrayClass2<CXStr>*)this)->Init(cap); }   // 0x00592840; dsum here and dsumE in Element() = dead reads, the inline-budget knob: Element() and both HashInit(int) inline, both of ArrayClass2.h's inits declined into the out-of-line copy as in the original (identical points measured: 24/64, 16/96; HashInit alone tips itself out first)
};

// +0x4: a member whose default constructor zeroes rep (an initializer of its own, not a store in the constructor body)
// Left on purpose (measured): ElemStr is CXStr (a string) in this file's own form; as CXStr (its header's fields at
// the same offsets) this function's code changes.
// It also carries inline member bodies that this function's code expands.
struct ElemStr {
    int rep;
    ElemStr() { rep = 0; }
};

// Left on purpose (measured): Element is CXMLSOMNode (a node) in this file's own form; as CXMLSOMNode (its header's fields at
// the same offsets) this function's code changes.
// It also carries inline member bodies that this function's code expands.
struct Element {
    int NodeType;
    ElemStr Name;    // +0x4
    int Value;
    HashInit Attributes;    // +0xc
    HashInit Children;    // +0x28
    int SourceFile;     // +0x44
    int SourceLine;     // +0x48
    int RefCount;     // +0x4c
    void* operator new(unsigned int sz) { return CXMLSOMNode::operator new(sz); }   // 0x00591b00 (the definer, CXMLSOMNode::operator new)
    Element() : Value(0), Attributes(0x20), Children(0x20)
    { int dsumE = ((char*)this)[0] + ((char*)this)[1] + ((char*)this)[2] + ((char*)this)[3] + ((char*)this)[4] + ((char*)this)[5] + ((char*)this)[6] + ((char*)this)[7] + ((char*)this)[8] + ((char*)this)[9] + ((char*)this)[10] + ((char*)this)[11] + ((char*)this)[12] + ((char*)this)[13] + ((char*)this)[14] + ((char*)this)[15] + ((char*)this)[16] + ((char*)this)[17] + ((char*)this)[18] + ((char*)this)[19] + ((char*)this)[20] + ((char*)this)[21] + ((char*)this)[22] + ((char*)this)[23] + ((char*)this)[24] + ((char*)this)[25] + ((char*)this)[26] + ((char*)this)[27] + ((char*)this)[28] + ((char*)this)[29] + ((char*)this)[30] + ((char*)this)[31];
        SourceFile = 0;
        RefCount = 1;
        NodeType = 0;
        SourceLine = -1;
    }
};


#include "CXMLSOMNodePtr.h"   // CXMLSOMNodePtr




// 0x00592040's body as the real ArrayClass2<CXMLSOMCursor>::operator= (the guard ctors A / B go through it: their cursor
// assign sites are depth 3 in the main, calls as eqgame); never emitted out of line here
template<> inline ArrayClass2<CXMLSOMCursor>& ArrayClass2<CXMLSOMCursor>::operator=(const ArrayClass2<CXMLSOMCursor>& other)   // 0x00592040
{
    Hash* dst = (Hash*)this;
    Hash* src = (Hash*)&other;
    if (dst != src) {
        ((ArrayClass2<CXMLSOMCursor>*)(dst))->Assure(0);   // 0x00592130
        if (dst->Pages) dst->Count = 0;
        if (src->Count) {
            ((ArrayClass2<CXMLSOMCursor>*)(dst))->Assure(src->Count);   // 0x00592130
            if (dst->Valid) {
                int i = 0;
                while (i < src->Count) {
                    ((ArrayClass2<CXMLSOMCursor>*)dst)->GetElementRefIdx(i).operator=(((ArrayClass2<CXMLSOMCursor>*)src)->GetElementRefIdx(i));   // 0x00592490 (2), 0x00592430
                    ++i;
                }
            }
            dst->Count = src->Count;
        }
    }
    return *this;
}

// Left on purpose: HashGuardA is a local helper of this CParam function for its class's ArrayClass2<CXMLSOMCursor> member (the saved cursors), used around 0x00592490; it goes with that function's own conversion (XML family work).
struct HashGuardA {
    Hash* myHash;
    CXMLSOMDocumentBase* ctx;
    HashGuardA(CParamScreenPiece* o, CXMLSOMDocumentBase* c) : myHash((Hash*)&o->SavedCursors), ctx(c) {
        *(ArrayClass2<CXMLSOMCursor>*)myHash = c->CursorStack;   // 0x00592040 (through the 0x00592040 body above)
    }
    ~HashGuardA() {
        int dd = ((char*)this)[0] + ((char*)this)[1] + ((char*)this)[2] + ((char*)this)[3] + ((char*)this)[4] + ((char*)this)[5] + ((char*)this)[6] + ((char*)this)[7] + ((char*)this)[8] + ((char*)this)[9] + ((char*)this)[10] + ((char*)this)[11] + ((char*)this)[12] + ((char*)this)[13] + ((char*)this)[14] + ((char*)this)[15] + ((char*)this)[16] + ((char*)this)[17] + ((char*)this)[18] + ((char*)this)[19] + ((char*)this)[20] + ((char*)this)[21] + ((char*)this)[22] + ((char*)this)[23] + ((char*)this)[24] + ((char*)this)[25] + ((char*)this)[26] + ((char*)this)[27] + ((char*)this)[28] + ((char*)this)[29] + ((char*)this)[30] + ((char*)this)[31] + ((char*)this)[32] + ((char*)this)[33] + ((char*)this)[34] + ((char*)this)[35] + ((char*)this)[36] + ((char*)this)[37] + ((char*)this)[38] + ((char*)this)[39] + ((char*)this)[40] + ((char*)this)[41] + ((char*)this)[42] + ((char*)this)[43] + ((char*)this)[44] + ((char*)this)[45] + ((char*)this)[46] + ((char*)this)[47] + ((char*)this)[48] + ((char*)this)[49] + ((char*)this)[50] + ((char*)this)[51] + ((char*)this)[52] + ((char*)this)[53] + ((char*)this)[54] + ((char*)this)[55] + ((char*)this)[56] + ((char*)this)[57] + ((char*)this)[58] + ((char*)this)[59] + ((char*)this)[60] + ((char*)this)[61] + ((char*)this)[62] + ((char*)this)[63];   // inline-cost knob (dead reads, DCE'd): see Hash::GetElementRefIdx's
        Hash* dst = (Hash*)&ctx->CursorStack;
        Hash* src = myHash;
        if (dst != src) {
            ((ArrayClass2<CXMLSOMCursor>*)(dst))->Assure(0);   // 0x00592130
            if (dst->Pages) dst->Count = 0;
            if (src->Count) {
                ((ArrayClass2<CXMLSOMCursor>*)(dst))->Assure(src->Count);   // 0x00592130
                if (dst->Valid) {
                    int i = 0;
                    while (i < src->Count) {
                        ((ArrayClass2<CXMLSOMCursor>*)dst)->GetElementRefIdx(i) = *(const CXMLSOMCursor*)((const Hash*)src)->GetElementRefIdx(i);   // 0x00592490's (2) / 0x00592430's bodies: calls in the main, inline in the copy 0x005b2ef0
                        ++i;
                    }
                }
                dst->Count = src->Count;
            }
        }
    }
};

// Left on purpose: HashGuardB is this function's local copy of the XML cursor-stack copy guard (its ctor and dtor copy the class's
// +0xC0 ArrayClass2<CXMLSOMCursor> and the document's +8 one both ways), not a view of ArrayClass2: it reaches the arrays through the
// labelled helper Hash, in the written-out forms this function's code needs; the guard class belongs to the XML family.
struct HashGuardB {
    Hash* myHash;
    CXMLSOMDocumentBase* ctx;
    HashGuardB(CParamScreenPiece* o, CXMLSOMDocumentBase* c) : myHash((Hash*)&o->SavedCursors), ctx(c) {
        *(ArrayClass2<CXMLSOMCursor>*)myHash = c->CursorStack;   // 0x00592040 (through the 0x00592040 body above)
    }
    ~HashGuardB() {
        Hash* dst = (Hash*)&ctx->CursorStack;
        Hash* src = myHash;
        if (dst != src) {
            ((ArrayClass2<CXMLSOMCursor>*)(dst))->Assure(0);   // 0x00592130
            if (dst->Pages) dst->Count = 0;
            if (src->Count) {
                ((ArrayClass2<CXMLSOMCursor>*)(dst))->Assure(src->Count);   // 0x00592130
                if (dst->Valid) {
                    int i = 0;
                    while (i < src->Count) {
                        ((ArrayClass2<CXMLSOMCursor>*)dst)->GetElementRefIdx(i) =   // 0x00592490's / 0x00592430's bodies: calls in the main, inline in the copy 0x005b2ef0
                            src->Pages[i >> src->PageShift][src->PageMask & i];
                        ++i;
                    }
                }
                dst->Count = src->Count;
            }
        }
    }
};

// Left on purpose: HashGuardC is this function's local copy of the XML cursor-stack copy guard (its ctor and dtor copy the class's
// +0xC0 ArrayClass2<CXMLSOMCursor> and the document's +8 one both ways), not a view of ArrayClass2: it reaches the arrays through the
// labelled helper Hash, in the written-out forms this function's code needs; the guard class belongs to the XML family.
struct HashGuardC {
    Hash* myHash;
    CXMLSOMDocumentBase* ctx;
    HashGuardC(CParamScreenPiece* o, CXMLSOMDocumentBase* c) : myHash((Hash*)&o->SavedCursors), ctx(c) {
        Hash* dst = myHash;
        Hash* src = (Hash*)&c->CursorStack;
        if (dst != src) {
            ((ArrayClass2<CXMLSOMCursor>*)(dst))->Assure(0);   // 0x00592130
            if (dst->Pages) dst->Count = 0;
            if (src->Count) {
                ((ArrayClass2<CXMLSOMCursor>*)(dst))->Assure(src->Count);   // 0x00592130
                if (dst->Valid) {
                    int i = 0;
                    while (i < src->Count) {
                        ((ArrayClass2<CXMLSOMCursor>*)dst)->GetElementRefIdx(i).operator=(   // 0x00592490, 0x00592430
                            src->Pages[i >> src->PageShift][src->PageMask & i]);
                        ++i;
                    }
                }
                dst->Count = src->Count;
            }
        }
    }
    ~HashGuardC() {
        *(Hash*)&ctx->CursorStack = *myHash;   // 0x00592040's body inline (the binary's 0x005b2ef0)
    }
};

// 0x005b91e0
bool CParamScreenPiece::WriteToXMLSOM(CXMLSOMDocument& bag)   // 0x005b91e0
{
    CParamClass::WriteToXMLSOM(bag); // 0x005b2660

    ((CXMLSOMDocumentBase*)&bag)->SetValue(CXStr("ScreenID"), ScreenID);   // 0x0058d0e0; 0x0062bdc0
    ((CXMLSOMDocumentBase*)&bag)->SetValue(CXStr("Font"), Font); // 0x0058d2b0; 0x0062bdb8
    ((CXMLSOMDocumentBase*)&bag)->SetValue(CXStr("RelativePosition"), RelativePosition); // 0x0058d370; 0x0062bda4

    {
        HashGuardA g(this, (CXMLSOMDocumentBase*)&bag);
        ((CXMLSOMDocumentBase*)&bag)->CursorNewChild();   // 0x0058b550
        CXMLSOMNodePtr* slot = &((CXMLSOMDocumentBase*)&bag)->Cursor().Node;   // 0x0058b510 (definer returns CXMLSOMCursor&)
        if (slot->Node == 0) {
            void* m = CXMLSOMNode::operator new(0x50);   // 0x00591b00 (the definer, CXMLSOMNode::operator new)
            CXMLSOMNode* v = (CXMLSOMNode*)m;
            if (v != 0) v = (CXMLSOMNode*)&v->CXMLSOMNode::CXMLSOMNode();   // 0x0058b490 (the definer's CXMLSOMNode constructor, called explicitly)
            else v = 0;
            slot->Node = v;
            v->RefCount = 1;
        }
        CXMLSOMNode* o = slot->Node;
        o->Name = "Location";   // CXStr::operator=(const char*) 0x00576190; 0x00624d40
        Location.WriteToXMLSOM(bag);
    }

    {
        HashGuardB g(this, (CXMLSOMDocumentBase*)&bag);
        ((CXMLSOMDocumentBase*)&bag)->CursorNewChild();   // 0x0058b550
        CXMLSOMNodePtr* slot = &((CXMLSOMDocumentBase*)&bag)->Cursor().Node;   // 0x0058b510 (definer returns CXMLSOMCursor&)
        if (slot->Node == 0) {
            void* m = CXMLSOMNode::operator new(0x50);   // 0x00591b00 (the definer, CXMLSOMNode::operator new)
            CXMLSOMNode* v = (CXMLSOMNode*)m;
            if (v != 0) v = (CXMLSOMNode*)&v->CXMLSOMNode::CXMLSOMNode();   // 0x0058b490 (the definer's CXMLSOMNode constructor, called explicitly)
            else v = 0;
            slot->Node = v;
            v->RefCount = 1;
        }
        CXMLSOMNode* o = slot->Node;
        o->Name = "Size";  // CXStr::operator=(const char*) 0x00576190; 0x0062ba70
        Size.WriteToXMLSOM(bag);
    }

    // ---- scalar properties (this+0x74..0x88) ----
    ((CXMLSOMDocumentBase*)&bag)->SetValue(CXStr("AutoStretch"), AutoStretch); // 0x0058d370; 0x0062bd98
    ((CXMLSOMDocumentBase*)&bag)->SetValue(CXStr("TopAnchorToTop"), TopAnchorToTop); // 0x0058d370; 0x0062bd88
    ((CXMLSOMDocumentBase*)&bag)->SetValue(CXStr("LeftAnchorToLeft"), LeftAnchorToLeft); // 0x0058d370; 0x0062bd74
    ((CXMLSOMDocumentBase*)&bag)->SetValue(CXStr("BottomAnchorToTop"), BottomAnchorToTop); // 0x0058d370; 0x0062bd60
    ((CXMLSOMDocumentBase*)&bag)->SetValue(CXStr("RightAnchorToLeft"), RightAnchorToLeft); // 0x0058d370; 0x0062bd4c
    ((CXMLSOMDocumentBase*)&bag)->SetValue(CXStr("TopAnchorOffset"), TopAnchorOffset); // 0x0058d2b0; 0x0062bd3c
    ((CXMLSOMDocumentBase*)&bag)->SetValue(CXStr("BottomAnchorOffset"), BottomAnchorOffset); // 0x0058d2b0; 0x0062bd28
    ((CXMLSOMDocumentBase*)&bag)->SetValue(CXStr("LeftAnchorOffset"), LeftAnchorOffset); // 0x0058d2b0; 0x0062bd14
    ((CXMLSOMDocumentBase*)&bag)->SetValue(CXStr("RightAnchorOffset"), RightAnchorOffset); // 0x0058d2b0; 0x0062bd00
    ((CXMLSOMDocumentBase*)&bag)->SetValue(CXStr("Text"), Text);   // 0x0058d0e0; 0x00613df4

    {
        HashGuardC g(this, (CXMLSOMDocumentBase*)&bag);
        ((CXMLSOMDocumentBase*)&bag)->CursorNewChild();   // 0x0058b550
        CXMLSOMNodePtr* slot = &((CXMLSOMDocumentBase*)&bag)->Cursor().Node;   // 0x0058b510 (definer returns CXMLSOMCursor&)
        if (slot->Node == 0) {
            Element* e = new Element();
            slot->Node = (CXMLSOMNode*)e;
            e->RefCount = 1;
        }
        CXMLSOMNode* o = slot->Node;
        o->Name = "TextColor";   // CXStr::operator=(const char*) 0x00576190; 0x0062bcf4
        TextColor.WriteToXMLSOM(bag);
    }

    return 1;
}
#pragma optimize("", on)
