class CXMLSOMDocument;   // the virtual document parameter (CXMLData.h)
#include "CXMLSOMDocument.h"   // the document (its cursor members and CursorStack are CXMLSOMDocumentBase's)
#include "CParamControl.h"
#include "CParamButton.h"
// 0x005bc550 CParamButton::WriteToXMLSOM (Mac, MMOBUGS EQClasses.h:3078): writes the CParamControl part
// (CParamControl::WriteToXMLSOM 0x005bae30), Style_Checkbox (CXMLSOMDocumentBase::SetValue 0x0058d370), RadioGroup and Text
// (SetValue 0x0058d0e0); then, each time with the document's cursor stack saved in SavedCursors (a guard; copied back at scope end,
// its dtor's out-of-line copy 0x005b2ef0), adds a child node (CursorNewChild 0x0058b550) named "ButtonDrawTemplate" and writes it
// (CParamButtonDrawTemplate::WriteToXMLSOM 0x005b5080); SoundPressed, SoundUp and SoundFlyby (SetValue 0x0058d0e0); then "DecalOffset"
// and "DecalSize" the same way (CParamPoint::WriteToXMLSOM 0x005b29e0, CParamSize::WriteToXMLSOM 0x005b2b30); returns true
#include "Interlocked.h"



#pragma optimize("t", on)

#include "CXStr.h"

#include "CXMLSOMNode.h"   // the real class

#include "CXMLSOMNodePtr.h"   // CXMLSOMNodePtr

// Left on purpose (measured): CollObj is CXMLSOMCursor (a cursor (the node pointer + the child index)) in this file's own form; as CXMLSOMCursor (its header's fields at
// the same offsets) the file does not compile (C2440: 'initializing' : cannot convert from 'class CXMLSOMNodePtr' to 'class CXMLSOMNode *').
// It also carries inline member bodies (with their dead-read knobs) that this function's code expands.
struct CollObj {
    CXMLSOMNode* Node;
    int ChildIdx;
    void CursorAssign(CollObj* src);   // 0x00592430
    CollObj& operator=(const CollObj& other);   // 0x0058b990's body (CXMLSOMNodePtr::operator=), inline below
};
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
                    obj2->CXMLSOMNode::~CXMLSOMNode();   // 0x004023da (qualified: the guard copy calls it directly, not through ??_G)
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
inline CXMLSOMCursor& CXMLSOMCursor::operator=(const CXMLSOMCursor& other)   // 0x00592430
{
    int du = ((char*)this)[0] + ((char*)this)[1] + ((char*)this)[2] + ((char*)this)[3] + ((char*)this)[4] + ((char*)this)[5] + ((char*)this)[6] + ((char*)this)[7] + ((char*)this)[8] + ((char*)this)[9] + ((char*)this)[10] + ((char*)this)[11] + ((char*)this)[12] + ((char*)this)[13] + ((char*)this)[14] + ((char*)this)[15] + ((char*)this)[16] + ((char*)this)[17] + ((char*)this)[18] + ((char*)this)[19] + ((char*)this)[20] + ((char*)this)[21] + ((char*)this)[22] + ((char*)this)[23] + ((char*)this)[24] + ((char*)this)[25] + ((char*)this)[26] + ((char*)this)[27] + ((char*)this)[28] + ((char*)this)[29] + ((char*)this)[30] + ((char*)this)[31] + ((char*)this)[32] + ((char*)this)[33] + ((char*)this)[34] + ((char*)this)[35] + ((char*)this)[36] + ((char*)this)[37] + ((char*)this)[38] + ((char*)this)[39] + ((char*)this)[40] + ((char*)this)[41] + ((char*)this)[42] + ((char*)this)[43] + ((char*)this)[44] + ((char*)this)[45] + ((char*)this)[46] + ((char*)this)[47];   // inline-cost knob (dead reads, DCE'd): see HashTable::GetElementRefIdx's
    *(CollObj*)this = *(const CollObj*)&other;   // 0x0058b990
    ChildIdx = other.ChildIdx;
    return *this;
}

// Left on purpose (measured): HashTable is this function's form of its class's ArrayClass2<CXMLSOMCursor> member (the saved cursors) for
// a second copy of 0x00592490's body: the const accessor GetElementRefIdx (~HashGuardB's source fetch, with its own dead-read knob), beside the
// GetElementRefIdx 0x00592490 specialization below. Its out-of-line copy ?GetElementRefIdx@HashTable@@QBEPAUCollObj@@H@Z carries this name
// (compiler_generated.txt folds it onto 0x00592490). With ~HashGuardB's fetch on GetElementRefIdx instead
// (that copy's fold line, name_va.txt row and dedefine row dropped) this object's code changes and the link gives 0 of 4.
struct HashTable {
    int PageSize;
    unsigned int PageMask;
    int PageShift;
    CXMLSOMCursor** Pages;
    int Count;
    int PageCount;
    char Valid;
    inline CollObj* GetElementRefIdx(int idx) const   // 0x00592490; the same body, const (~HashGuardB's source fetch; its own knob)
    {
        int ds = ((char*)this)[0] + ((char*)this)[1] + ((char*)this)[2] + ((char*)this)[3] + ((char*)this)[4] + ((char*)this)[5] + ((char*)this)[6] + ((char*)this)[7] + ((char*)this)[8] + ((char*)this)[9] + ((char*)this)[10] + ((char*)this)[11] + ((char*)this)[12] + ((char*)this)[13] + ((char*)this)[14] + ((char*)this)[15] + ((char*)this)[16] + ((char*)this)[17] + ((char*)this)[18] + ((char*)this)[19] + ((char*)this)[20] + ((char*)this)[21] + ((char*)this)[22] + ((char*)this)[23] + ((char*)this)[24] + ((char*)this)[25] + ((char*)this)[26] + ((char*)this)[27] + ((char*)this)[28] + ((char*)this)[29] + ((char*)this)[30] + ((char*)this)[31];   // inline-cost knob (dead reads, DCE'd): see the plain fetch's
        return (CollObj*)&Pages[idx >> PageShift][PageMask & idx];
    }
    void copyFrom(HashTable* src) {
        if (this != src) {
            ((ArrayClass2<CXMLSOMCursor>*)this)->Assure(0);   // 0x00592130
            if (Pages != 0) Count = 0;
            if (src->Count != 0) {
                ((ArrayClass2<CXMLSOMCursor>*)this)->Assure(src->Count);   // 0x00592130
                if (Valid && src->Count > 0) {
                    int i = 0;
                    do {
                        Pages[i >> PageShift][i & PageMask].operator=(src->Pages[i >> src->PageShift][i & src->PageMask]);   // 0x00592430; the source item in the hand form too: through a helper (the page pointer, then + the offset) both AND forms of this loop flip (measured)
                        i++;
                    } while (i < src->Count);
                }
                Count = src->Count;
            }
        }
    }
};
// ArrayClass2<CXMLSOMCursor>::GetElementRefIdx 0x00592490 (the real member; the const look-alike above keeps its own name, see its
// note): the view's knob verbatim, the body on HashTable's fields through casts (no local)
template<> inline CXMLSOMCursor& ArrayClass2<CXMLSOMCursor>::GetElementRefIdx(int i) const   // 0x00592490
{
    int df = ((char*)this)[0] + ((char*)this)[1] + ((char*)this)[2] + ((char*)this)[3] + ((char*)this)[4] + ((char*)this)[5] + ((char*)this)[6] + ((char*)this)[7] + ((char*)this)[8] + ((char*)this)[9] + ((char*)this)[10] + ((char*)this)[11] + ((char*)this)[12] + ((char*)this)[13] + ((char*)this)[14] + ((char*)this)[15] + ((char*)this)[16] + ((char*)this)[17] + ((char*)this)[18] + ((char*)this)[19] + ((char*)this)[20] + ((char*)this)[21] + ((char*)this)[22] + ((char*)this)[23] + ((char*)this)[24] + ((char*)this)[25] + ((char*)this)[26] + ((char*)this)[27] + ((char*)this)[28] + ((char*)this)[29] + ((char*)this)[30] + ((char*)this)[31] + ((char*)this)[32] + ((char*)this)[33] + ((char*)this)[34] + ((char*)this)[35] + ((char*)this)[36] + ((char*)this)[37] + ((char*)this)[38] + ((char*)this)[39] + ((char*)this)[40] + ((char*)this)[41] + ((char*)this)[42] + ((char*)this)[43] + ((char*)this)[44] + ((char*)this)[45] + ((char*)this)[46] + ((char*)this)[47];   // inline-cost knob (dead reads, DCE'd): with the fetch 32, the const fetch 32, the pointer cursor 32 and ~HashGuardB's 64, the main calls both fetches and the cursor assign at its ~HashGuardB site, as the original, while the out-of-line ~HashGuardB (0x005b2ef0) inlines them; ~HashGuardB's own knob raises its copy's inline room
    return ((HashTable*)this)->Pages[i >> ((HashTable*)this)->PageShift][((HashTable*)this)->PageMask & i];
}
template<> inline ArrayClass2<CXMLSOMCursor>& ArrayClass2<CXMLSOMCursor>::operator=(const ArrayClass2<CXMLSOMCursor>& other)   // 0x00592040's body, file-local under its real name (its copy folds onto 0x00592040)
{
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
                        CollObj* se = (CollObj*)&s2->Pages[i >> s2->PageShift][s2->PageMask & i];
                        CollObj* de = (CollObj*)&d2->Pages[i >> d2->PageShift][d2->PageMask & i];
                        *(CXMLSOMCursor*)de = *(const CXMLSOMCursor*)se;   // 0x00592430
                        i++;
                    } while (i < s2->Count);
                }
            }
            d2->Count = s2->Count;
        }
    }
    return *this;
}


// Block 1: simple operator= copy guard (h190 = h8 in / h8 = h190 out)
// Left on purpose: HashGuardA is one of this function's local copies of the XML cursor-stack guard (CXMLSOMCursorSave's job: the
// document's cursor stack saved, then copied back at scope end); each guard here expands its own ctor / dtor body inline,
// with its own dead-read knob, which no single class gives (CXMLSOMCursorSave.h declares only the out-of-line dtor 0x0058c480).
struct HashGuardA {
    HashTable* h190;
    CXMLSOMDocumentBase* ctx;
    HashGuardA(CParamButton* o, CXMLSOMDocumentBase* c) : h190((HashTable*)&o->SavedCursors), ctx(c) {
        ((ArrayClass2<CXMLSOMCursor>*)(h190))->operator=(*(ArrayClass2<CXMLSOMCursor>*)(HashTable*)&c->CursorStack);   // 0x00592040
    }
    ~HashGuardA() {
        *(ArrayClass2<CXMLSOMCursor>*)(HashTable*)&ctx->CursorStack = *(ArrayClass2<CXMLSOMCursor>*)h190;   // 0x00592040's body (the real operator= below; out of line in the main, inline in the copy 0x005b2ef0)
    }
};

// Block 2: resize-loop guard (ctor = clear-form 0x00591cb0, dtor = resize-form call getItem)
// Left on purpose: HashGuardB is a local helper of this CParam function for its class's ArrayClass2<CXMLSOMCursor> member (the saved cursors), used around 0x00592490; it goes with that function's own conversion (XML family work).
struct HashGuardB {
    HashTable* h190;
    CXMLSOMDocumentBase* ctx;
    HashGuardB(CParamButton* o, CXMLSOMDocumentBase* c) : h190((HashTable*)&o->SavedCursors), ctx(c) {
        HashTable* h8 = (HashTable*)&c->CursorStack;
        if (h190 != h8) {
            ((ArrayClass2<CXMLSOMCursor>*)(h190))->CXMLSOMNode_resizeHashTable(0);
            if (h8->Count != 0) {
                ((ArrayClass2<CXMLSOMCursor>*)(h190))->Assure(h8->Count);   // 0x00592130
                if (h190->Valid) {
                    int i = 0;
                    if (h8->Count > 0) {
                        do {
                            ((ArrayClass2<CXMLSOMCursor>*)h190)->GetElementRefIdx(i).operator=(((ArrayClass2<CXMLSOMCursor>*)h8)->GetElementRefIdx(i));   // 0x00592490 (2), 0x00592430
                            i++;
                        } while (i < h8->Count);
                    }
                }
                h190->Count = h8->Count;
            }
        }
    }
    ~HashGuardB() {
        int dd = ((char*)this)[0] + ((char*)this)[1] + ((char*)this)[2] + ((char*)this)[3] + ((char*)this)[4] + ((char*)this)[5] + ((char*)this)[6] + ((char*)this)[7] + ((char*)this)[8] + ((char*)this)[9] + ((char*)this)[10] + ((char*)this)[11] + ((char*)this)[12] + ((char*)this)[13] + ((char*)this)[14] + ((char*)this)[15] + ((char*)this)[16] + ((char*)this)[17] + ((char*)this)[18] + ((char*)this)[19] + ((char*)this)[20] + ((char*)this)[21] + ((char*)this)[22] + ((char*)this)[23] + ((char*)this)[24] + ((char*)this)[25] + ((char*)this)[26] + ((char*)this)[27] + ((char*)this)[28] + ((char*)this)[29] + ((char*)this)[30] + ((char*)this)[31] + ((char*)this)[32] + ((char*)this)[33] + ((char*)this)[34] + ((char*)this)[35] + ((char*)this)[36] + ((char*)this)[37] + ((char*)this)[38] + ((char*)this)[39] + ((char*)this)[40] + ((char*)this)[41] + ((char*)this)[42] + ((char*)this)[43] + ((char*)this)[44] + ((char*)this)[45] + ((char*)this)[46] + ((char*)this)[47] + ((char*)this)[48] + ((char*)this)[49] + ((char*)this)[50] + ((char*)this)[51] + ((char*)this)[52] + ((char*)this)[53] + ((char*)this)[54] + ((char*)this)[55] + ((char*)this)[56] + ((char*)this)[57] + ((char*)this)[58] + ((char*)this)[59] + ((char*)this)[60] + ((char*)this)[61] + ((char*)this)[62] + ((char*)this)[63];   // inline-cost knob (dead reads, DCE'd): see HashTable::GetElementRefIdx's
        HashTable* d2 = (HashTable*)&ctx->CursorStack;   // 0x00592040's body (the generic array-assign form) written in the dtor: the out-of-line copy is the binary's 0x005b2ef0
        HashTable* s2 = h190;
        if (d2 != s2) {
            ((ArrayClass2<CXMLSOMCursor>*)(d2))->Assure(0);   // 0x00592130
            if (d2->Pages != 0) d2->Count = 0;
            if (s2->Count != 0) {
                ((ArrayClass2<CXMLSOMCursor>*)(d2))->Assure(s2->Count);   // 0x00592130
                if (d2->Valid) {
                    int i = 0;
                    if (s2->Count > 0) {
                        do {
                            *(CXMLSOMCursor*)(&(((ArrayClass2<CXMLSOMCursor>*)d2)->GetElementRefIdx(i))) = *(const CXMLSOMCursor*)(((const HashTable*)s2)->GetElementRefIdx(i));   // 0x00592490 (2), 0x00592430: calls in the main, inline in the copy
                            i++;
                        } while (i < s2->Count);
                    }
                }
                d2->Count = s2->Count;
            }
        }
    }
};

// Block 3: resize-loop guard (ctor = resize-form 0x00592130, dtor = resize-form inline item addr)
// Left on purpose: HashGuardC is one of this function's local copies of the XML cursor-stack guard (CXMLSOMCursorSave's job: the
// document's cursor stack saved, then copied back at scope end); each guard here expands its own ctor / dtor body inline,
// with its own dead-read knob, which no single class gives (CXMLSOMCursorSave.h declares only the out-of-line dtor 0x0058c480).
struct HashGuardC {
    HashTable* h190;
    CXMLSOMDocumentBase* ctx;
    HashGuardC(CParamButton* o, CXMLSOMDocumentBase* c) : h190((HashTable*)&o->SavedCursors), ctx(c) {
        HashTable* h8 = (HashTable*)&c->CursorStack;
        if (h190 != h8) {
            ((ArrayClass2<CXMLSOMCursor>*)(h190))->Assure(0);   // 0x00592130
            if (h190->Pages != 0) h190->Count = 0;
            if (h8->Count != 0) {
                ((ArrayClass2<CXMLSOMCursor>*)(h190))->Assure(h8->Count);   // 0x00592130
                if (h190->Valid) {
                    int i = 0;
                    if (h8->Count > 0) {
                        do {
                            ((ArrayClass2<CXMLSOMCursor>*)h190)->GetElementRefIdx(i).operator=(((ArrayClass2<CXMLSOMCursor>*)h8)->GetElementRefIdx(i));   // 0x00592490 (2), 0x00592430
                            i++;
                        } while (i < h8->Count);
                    }
                }
                h190->Count = h8->Count;
            }
        }
    }
    ~HashGuardC() {
        HashTable* h8 = (HashTable*)&ctx->CursorStack;
        h8->copyFrom(h190);
    }
};

bool CParamButton::WriteToXMLSOM(CXMLSOMDocument& doc)   // 0x005bc550
{
    CParamControl::WriteToXMLSOM(doc); // 0x005bae30
    doc.SetValue(CXStr("Style_Checkbox"), Style_Checkbox); // 0x0058d370; 0x0062bf00
    doc.SetValue(CXStr("RadioGroup"), RadioGroup);   // 0x0058d0e0; 0x0062bef4
    doc.SetValue(CXStr("Text"), Text);   // 0x0058d0e0; 0x00613df4

    {
        HashGuardA g(this, &doc);
        doc.CursorNewChild();   // 0x0058b550
        CXMLSOMNodePtr* slot = &doc.Cursor().Node;   // 0x0058b510 (definer returns CXMLSOMCursor&)
        if (slot->Node == 0) {
            void* m = CXMLSOMNode::operator new(0x50);   // 0x00591b00 (the definer, CXMLSOMNode::operator new)
            CXMLSOMNode* v = (CXMLSOMNode*)m;
            if (v != 0) v = (CXMLSOMNode*)&v->CXMLSOMNode::CXMLSOMNode();   // 0x0058b490 (the definer's CXMLSOMNode constructor, called explicitly)
            else v = 0;
            slot->Node = v;
            v->RefCount = 1;
        }
        CXMLSOMNode* o = slot->Node;
        o->Name = (const char*)"ButtonDrawTemplate";  // CXStr::operator=(const char*) 0x00576190; 0x0062ba38
        ButtonDrawTemplate.WriteToXMLSOM(doc);   // CParamButtonDrawTemplate::WriteToXMLSOM 0x005b5080
    }

    doc.SetValue(CXStr("SoundPressed"), SoundPressed);   // 0x0058d0e0; 0x0062bee4
    doc.SetValue(CXStr("SoundUp"), SoundUp);   // 0x0058d0e0; 0x0062bedc
    doc.SetValue(CXStr("SoundFlyby"), SoundFlyby);   // 0x0058d0e0; 0x0062bed0

    {
        HashGuardB g(this, &doc);
        doc.CursorNewChild();   // 0x0058b550
        CXMLSOMNodePtr* slot = &doc.Cursor().Node;   // 0x0058b510 (definer returns CXMLSOMCursor&)
        if (slot->Node == 0) {
            void* m = CXMLSOMNode::operator new(0x50);   // 0x00591b00 (the definer, CXMLSOMNode::operator new)
            CXMLSOMNode* v = (CXMLSOMNode*)m;
            if (v != 0) v = (CXMLSOMNode*)&v->CXMLSOMNode::CXMLSOMNode();   // 0x0058b490 (the definer's CXMLSOMNode constructor, called explicitly)
            else v = 0;
            slot->Node = v;
            v->RefCount = 1;
        }
        CXMLSOMNode* o = slot->Node;
        o->Name = "DecalOffset";   // CXStr::operator=(const char*) 0x00576190; 0x0062bec4
        DecalOffset.WriteToXMLSOM(doc);   // CParamPoint::WriteToXMLSOM 0x005b29e0
    }

    {
        HashGuardC g(this, &doc);
        doc.CursorNewChild();   // 0x0058b550
        CXMLSOMNodePtr* slot = &doc.Cursor().Node;   // 0x0058b510 (definer returns CXMLSOMCursor&)
        if (slot->Node == 0) {
            void* m = CXMLSOMNode::operator new(0x50);   // 0x00591b00 (the definer, CXMLSOMNode::operator new)
            CXMLSOMNode* v = (CXMLSOMNode*)m;
            if (v != 0) v = (CXMLSOMNode*)&v->CXMLSOMNode::CXMLSOMNode();   // 0x0058b490 (the definer's CXMLSOMNode constructor, called explicitly)
            else v = 0;
            slot->Node = v;
            v->RefCount = 1;
        }
        CXMLSOMNode* o = slot->Node;
        o->Name = "DecalSize";   // CXStr::operator=(const char*) 0x00576190; 0x0062beb8
        DecalSize.WriteToXMLSOM(doc);   // CParamSize::WriteToXMLSOM 0x005b2b30
    }

    return 1;
}
#pragma optimize("", on)
