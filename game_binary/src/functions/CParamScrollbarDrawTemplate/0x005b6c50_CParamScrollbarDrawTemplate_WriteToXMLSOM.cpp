class CXMLSOMDocument;   // the virtual document parameter (CXMLData.h)
// 0x005b6c50 CParamScrollbarDrawTemplate::WriteToXMLSOM (Mac, MMOBUGS EQClasses.h:3378): CParamClass's part (0x005b2660); then a new
// child node for each of UpButton, DownButton and Thumb, named and written (the document's cursor stack saved in SavedCursors around
// each), MiddleTextureInfo (CXMLSOMDocumentBase::SetValue 0x0058d0e0), then MiddleTint's child; returns true
#include "Interlocked.h"



#include "CXStr.h"
#include "CXMLSOMCursor.h"
#include "ArrayClass2.h"
#include "CParamClass.h"   // CParamClass::WriteToXMLSOM 0x005b2660
#pragma optimize("t", on)

#include "CXMLSOMNode.h"   // the real class
#include "CXMLSOMDocumentBase.h"   // the real class

#include "CXMLSOMNodePtr.h"   // CXMLSOMNodePtr

// Left on purpose (measured): CollObj is CXMLSOMCursor (a cursor (the node pointer + the child index)) in this file's own form; as CXMLSOMCursor (its header's fields at
// the same offsets) the file does not compile (C2084: function 'class CXMLSOMCursor &__thiscall CXMLSOMCursor::operator =(const class CXMLSOMCursor).
// It also carries inline member bodies (with their dead-read knobs) that this function's code expands.
struct CollObj {   // the 8-byte element (CXMLSOMCursor: the node pointer + the index)
    CXMLSOMNode* Node;
    int ChildIdx;
    // 0x00592430's body (CXMLSOMCursor::operator=): the node assign + the index, behind an inline-cost knob: the main's
    // inlined ~HashGuard2 calls it out of line (0x00592430), the out-of-line ~HashGuard2 inlines it (the binary's 0x005b2ef0)
    // 0x00592430's body is CXMLSOMCursor::operator= right after this struct
    CollObj& operator=(const CollObj& other);   // 0x0058b990's body (CXMLSOMNodePtr::operator=), inline below
};
// 0x00592430 under its real name, at the in-class body's place, with the view's body and knob
inline CXMLSOMCursor& CXMLSOMCursor::operator=(const CXMLSOMCursor& other)   // 0x00592430
{
    int dk = ((char*)this)[0] + ((char*)this)[1] + ((char*)this)[2] + ((char*)this)[3] + ((char*)this)[4] + ((char*)this)[5] + ((char*)this)[6] + ((char*)this)[7] + ((char*)this)[8] + ((char*)this)[9] + ((char*)this)[10] + ((char*)this)[11];   // inline-cost knob (dead reads, DCE'd): 12 reads (12 to 16 work, with operator='s 14 to 16): the main calls it (2 sites, as eqgame), the out-of-line ~HashGuard_6c50 / ~HashGuard2 inline it
    *(CollObj*)this = *(const CollObj*)&other;   // 0x0058b990
    ChildIdx = other.ChildIdx;
    return *this;
}

inline CollObj& CollObj::operator=(const CollObj& other)   // 0x0058b990's body
{
    CollObj* source = (CollObj*)&other;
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
                    obj2->CXMLSOMNode::~CXMLSOMNode();   // 0x004023da (qualified: a direct call, not ??_G with 0)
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

// ArrayClass2<CXMLSOMCursor>::GetElementRefIdx 0x00592490 under its real name, the view's body as a file-local specialization (direct casts, no
// local): a call in the main's inlined ~HashGuard2, inline in the out-of-line ~HashGuard2 (the binary's 0x005b2ef0); so this
// file's out-of-line copy is 0x00592490's ?GetElementRefIdx@?$ArrayClass2@VCXMLSOMCursor@@@@QBEAAVCXMLSOMCursor@@H@Z
template<> inline CXMLSOMCursor& ArrayClass2<CXMLSOMCursor>::GetElementRefIdx(int idx) const   // 0x00592490
{
    int df = ((char*)this)[0] + ((char*)this)[1] + ((char*)this)[2] + ((char*)this)[3] + ((char*)this)[4] + ((char*)this)[5] + ((char*)this)[6] + ((char*)this)[7] + ((char*)this)[8] + ((char*)this)[9] + ((char*)this)[10] + ((char*)this)[11] + ((char*)this)[12] + ((char*)this)[13] + ((char*)this)[14] + ((char*)this)[15] + ((char*)this)[16] + ((char*)this)[17] + ((char*)this)[18] + ((char*)this)[19] + ((char*)this)[20] + ((char*)this)[21] + ((char*)this)[22] + ((char*)this)[23];   // inline-cost knob (dead reads, DCE'd): 24 (16-32 work): the main calls its 3 sites as eqgame, ~HashGuard2's copy inlines
    return this->Pages[idx >> this->PageShift][idx & this->PageMask];
}
// ArrayClass2<CXMLSOMCursor>::operator= 0x00592040 under its real name, its body as a
// file-local specialization (direct casts, no local): out of line in the main (its 3 HashGuard_6c50 ctor / dtor pairs call it, as
// eqgame), inline in the out-of-line ~HashGuard_6c50 (the binary's 0x005b2ef0, the funclets' target)
template<> inline ArrayClass2<CXMLSOMCursor>& ArrayClass2<CXMLSOMCursor>::operator=(const ArrayClass2<CXMLSOMCursor>& other)   // 0x00592040
{
    int dq = ((char*)this)[0] + ((char*)this)[1] + ((char*)this)[2] + ((char*)this)[3] + ((char*)this)[4] + ((char*)this)[5] + ((char*)this)[6] + ((char*)this)[7] + ((char*)this)[8] + ((char*)this)[9] + ((char*)this)[10] + ((char*)this)[11] + ((char*)this)[12] + ((char*)this)[13] + ((char*)this)[14] + ((char*)this)[15];   // inline-cost knob (dead reads, DCE'd)
    if ((ArrayClass2<CXMLSOMCursor>*)this != (const ArrayClass2<CXMLSOMCursor>*)&other) {
        Assure(0);   // 0x00592130
        if (this->Pages != 0)
            this->Count = 0;
        if (other.Count != 0) {
            Assure(other.Count);   // 0x00592130
            if (this->Valid && other.Count > 0) {
                int i = 0;
                do {
                    GetElementRefIdx(i) = other.Pages[i >> other.PageShift][other.PageMask & i];   // 0x00592490's / 0x00592430's bodies
                    i++;
                } while (i < other.Count);
            }
            this->Count = other.Count;
        }
    }
    return *this;
}


#include "CParamScrollbarDrawTemplate.h"   // the real class

// Source shape: the guard holds (h148, coll); h148 is computed from the owner inside the ctor, the cursor stack from coll in the bodies
// its out-of-line dtor (the unwind funclets' target) is 0x005b2ef0's 240-B body: ArrayClass2<CXMLSOMCursor>::operator= 0x00592040 inline there,
// out of line in the main's 3 inlined ~HashGuard_6c50 sites (as eqgame)
// Left on purpose: HashGuard_6c50 is one of this function's local copies of the XML cursor-stack guard (CXMLSOMCursorSave's job: the
// document's cursor stack saved, then copied back at scope end); each guard here expands its own ctor / dtor body inline,
// with its own dead-read knob, which no single class gives (CXMLSOMCursorSave.h declares only the out-of-line dtor 0x0058c480).
struct HashGuard_6c50 {
    ArrayClass2<CXMLSOMCursor>* h148;
    CXMLSOMDocumentBase* coll;
    HashGuard_6c50(CParamScrollbarDrawTemplate* o, CXMLSOMDocumentBase* c) : h148(&o->SavedCursors), coll(c) {
        h148->operator=(*(ArrayClass2<CXMLSOMCursor>*)&c->CursorStack);   // 0x00592040
    }
    ~HashGuard_6c50() {
        coll->CursorStack.operator=(*(ArrayClass2<CXMLSOMCursor>*)h148);   // 0x00592040 (out of line in the main, inline in the copy 0x005b2ef0)
    }
};

// Left on purpose: HashGuard2 is one of this function's local copies of the XML cursor-stack guard (CXMLSOMCursorSave's job: the
// document's cursor stack saved, then copied back at scope end); each guard here expands its own ctor / dtor body inline,
// with its own dead-read knob, which no single class gives (CXMLSOMCursorSave.h declares only the out-of-line dtor 0x0058c480).
struct HashGuard2 {
    ArrayClass2<CXMLSOMCursor>* h148;
    CXMLSOMDocumentBase* coll;
    HashGuard2(CParamScrollbarDrawTemplate* o, CXMLSOMDocumentBase* c) : h148(&o->SavedCursors), coll(c) {
        int dc = ((char*)this)[0] + ((char*)this)[1] + ((char*)this)[2] + ((char*)this)[3] + ((char*)this)[4] + ((char*)this)[5] + ((char*)this)[6] + ((char*)this)[7] + ((char*)this)[8] + ((char*)this)[9] + ((char*)this)[10] + ((char*)this)[11] + ((char*)this)[12] + ((char*)this)[13] + ((char*)this)[14] + ((char*)this)[15] + ((char*)this)[16] + ((char*)this)[17] + ((char*)this)[18] + ((char*)this)[19] + ((char*)this)[20] + ((char*)this)[21] + ((char*)this)[22] + ((char*)this)[23] + ((char*)this)[24] + ((char*)this)[25] + ((char*)this)[26] + ((char*)this)[27] + ((char*)this)[28] + ((char*)this)[29] + ((char*)this)[30] + ((char*)this)[31] + ((char*)this)[32] + ((char*)this)[33] + ((char*)this)[34] + ((char*)this)[35] + ((char*)this)[36] + ((char*)this)[37] + ((char*)this)[38] + ((char*)this)[39] + ((char*)this)[40] + ((char*)this)[41] + ((char*)this)[42] + ((char*)this)[43] + ((char*)this)[44] + ((char*)this)[45] + ((char*)this)[46] + ((char*)this)[47] + ((char*)this)[48] + ((char*)this)[49] + ((char*)this)[50] + ((char*)this)[51] + ((char*)this)[52] + ((char*)this)[53] + ((char*)this)[54] + ((char*)this)[55] + ((char*)this)[56] + ((char*)this)[57] + ((char*)this)[58] + ((char*)this)[59] + ((char*)this)[60] + ((char*)this)[61] + ((char*)this)[62] + ((char*)this)[63] + ((char*)this)[64] + ((char*)this)[65] + ((char*)this)[66] + ((char*)this)[67] + ((char*)this)[68] + ((char*)this)[69] + ((char*)this)[70] + ((char*)this)[71] + ((char*)this)[72] + ((char*)this)[73] + ((char*)this)[74] + ((char*)this)[75] + ((char*)this)[76] + ((char*)this)[77] + ((char*)this)[78] + ((char*)this)[79] + ((char*)this)[80] + ((char*)this)[81] + ((char*)this)[82] + ((char*)this)[83] + ((char*)this)[84] + ((char*)this)[85] + ((char*)this)[86] + ((char*)this)[87] + ((char*)this)[88] + ((char*)this)[89] + ((char*)this)[90] + ((char*)this)[91] + ((char*)this)[92] + ((char*)this)[93] + ((char*)this)[94] + ((char*)this)[95];   // inline-cost knob (dead reads, DCE'd)
        ArrayClass2<CXMLSOMCursor>* c8 = &c->CursorStack;
        if (h148 != c8) {
            h148->CXMLSOMNode_resizeHashTable(0);
            if (c8->Count != 0) {
                h148->Assure(c8->Count);   // 0x00592130
                if (h148->Valid) {
                    int i = 0;
                    if (c8->Count > 0) {
                        do {
                            h148->GetElementRefIdx(i).operator=(c8->GetElementRefIdx(i));   // 0x00592490 (2), 0x00592430
                            i++;
                        } while (i < c8->Count);
                    }
                }
                h148->Count = c8->Count;
            }
        }
    }
    ~HashGuard2() {
        ArrayClass2<CXMLSOMCursor>* d2 = &coll->CursorStack;   // 0x00592040's body (the generic array-assign form) written in the dtor
        ArrayClass2<CXMLSOMCursor>* s2 = h148;
        if (d2 != s2) {
            d2->Assure(0);   // 0x00592130
            if (d2->Pages != 0)
                d2->Count = 0;
            if (s2->Count != 0) {
                d2->Assure(s2->Count);   // 0x00592130
                if (d2->Valid != 0) {
                    int i = 0;
                    if (s2->Count > 0) {
                        do {
                            ArrayClass2<CXMLSOMCursor>* s = (ArrayClass2<CXMLSOMCursor>*)&s2->PageSize;   // Source shape: the source base as a computed address, not a copy of s2 (measured)
                            d2->GetElementRefIdx(i) = s->Pages[i >> s->PageShift][i & s->PageMask];   // 0x00592490's / 0x00592430's bodies (calls in the main, inline in the copy 0x005b2ef0); the source item anonymous, not a named local (measured)
                            i++;
                        } while (i < s2->Count);
                    }
                }
                d2->Count = s2->Count;
            }
        }
    }
};

bool CParamScrollbarDrawTemplate::WriteToXMLSOM(CXMLSOMDocument& coll)   // 0x005b6c50
{
    CParamClass::WriteToXMLSOM(coll);   // 0x005b2660 (the base-class member, called directly)

    // UpButton
    {
        HashGuard_6c50 g(this, (CXMLSOMDocumentBase*)&coll);
        ((CXMLSOMDocumentBase*)&coll)->CursorNewChild();   // 0x0058b550
        CXMLSOMNodePtr* slot = &((CXMLSOMDocumentBase*)&coll)->Cursor().Node;   // 0x0058b510 (definer returns CXMLSOMCursor&)
        slot->Assure();   // 0x0058b250
        CXMLSOMNode* o = slot->Node;
        o->Name = "UpButton";   // 0x005fced0
        UpButton.WriteToXMLSOM(coll);
    }

    // DownButton
    {
        HashGuard_6c50 g(this, (CXMLSOMDocumentBase*)&coll);
        ((CXMLSOMDocumentBase*)&coll)->CursorNewChild();   // 0x0058b550
        CXMLSOMNodePtr* slot = &((CXMLSOMDocumentBase*)&coll)->Cursor().Node;   // 0x0058b510 (definer returns CXMLSOMCursor&)
        if (slot->Node == 0) {
            void* m = CXMLSOMNode::operator new(0x50);   // 0x00591b00 (the definer, CXMLSOMNode::operator new)
            CXMLSOMNode* v = (CXMLSOMNode*)m;
            if (v != 0)
                v = (CXMLSOMNode*)&v->CXMLSOMNode::CXMLSOMNode();   // 0x0058b490 (the definer's CXMLSOMNode constructor, called explicitly)
            else
                v = 0;
            slot->Node = v;
            v->RefCount = 1;
        }
        CXMLSOMNode* o = slot->Node;
        o->Name = "DownButton";   // 0x0062bc9c
        DownButton.WriteToXMLSOM(coll);
    }

    // Thumb
    {
        HashGuard_6c50 g(this, (CXMLSOMDocumentBase*)&coll);
        ((CXMLSOMDocumentBase*)&coll)->CursorNewChild();   // 0x0058b550
        CXMLSOMNodePtr* slot = &((CXMLSOMDocumentBase*)&coll)->Cursor().Node;   // 0x0058b510 (definer returns CXMLSOMCursor&)
        if (slot->Node == 0) {
            void* m = CXMLSOMNode::operator new(0x50);   // 0x00591b00 (the definer, CXMLSOMNode::operator new)
            CXMLSOMNode* v = (CXMLSOMNode*)m;
            if (v != 0)
                v = (CXMLSOMNode*)&v->CXMLSOMNode::CXMLSOMNode();   // 0x0058b490 (the definer's CXMLSOMNode constructor, called explicitly)
            else
                v = 0;
            slot->Node = v;
            v->RefCount = 1;
        }
        CXMLSOMNode* o = slot->Node;
        o->Name = "Thumb";   // 0x0062bc94
        Thumb.WriteToXMLSOM(coll);
    }

    // MiddleTextureInfo
    ((CXMLSOMDocumentBase*)&coll)->SetValue(CXStr("MiddleTextureInfo"), MiddleTextureInfo);   // 0x0058d0e0 (result unused); 0x0062bc80

    // MiddleTint
    {
        HashGuard2 g(this, (CXMLSOMDocumentBase*)&coll);
        ((CXMLSOMDocumentBase*)&coll)->CursorNewChild();   // 0x0058b550
        CXMLSOMNodePtr* slot = &((CXMLSOMDocumentBase*)&coll)->Cursor().Node;   // 0x0058b510 (definer returns CXMLSOMCursor&)
        if (slot->Node == 0) {
            void* m = CXMLSOMNode::operator new(0x50);   // 0x00591b00 (the definer, CXMLSOMNode::operator new)
            CXMLSOMNode* v = (CXMLSOMNode*)m;
            if (v != 0)
                v = (CXMLSOMNode*)&v->CXMLSOMNode::CXMLSOMNode();   // 0x0058b490 (the definer's CXMLSOMNode constructor, called explicitly)
            else
                v = 0;
            slot->Node = v;
            v->RefCount = 1;
        }
        CXMLSOMNode* o = slot->Node;
        o->Name = "MiddleTint";   // 0x0062bc74
        MiddleTint.WriteToXMLSOM(coll);
    }

    return 1;
}
#pragma optimize("", on)
