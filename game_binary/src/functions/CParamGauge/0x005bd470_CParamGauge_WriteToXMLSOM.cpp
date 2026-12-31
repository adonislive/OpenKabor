class CXMLSOMDocument;   // the virtual document parameter (CXMLData.h)
#include "CXMLSOMDocumentBase.h"
#include "CParamControl.h"
// 0x005bd470 CParamGauge::WriteToXMLSOM (Mac, MMOBUGS EQClasses.h:3204): writes the CParamControl part
// (CParamControl::WriteToXMLSOM 0x005bae30); then, each time with the document's cursor stack saved in SavedCursors (a guard; copied
// back at scope end, its dtor's out-of-line copy 0x005b2ef0, the EH unwind's target at each of the three states), adds a child node
// (CursorNewChild 0x0058b550) named "GaugeDrawTemplate" and writes it (CParamGaugeDrawTemplate::WriteToXMLSOM 0x005b56b0, a virtual);
// EQType (CXMLSOMDocumentBase::SetValue 0x0058d2b0); "FillTint" the same way (CParamRGB::WriteToXMLSOM 0x005b2840); DrawLinesFill
// (SetValue 0x0058d370); "LinesFillTint"; then the text and gauge offsets (SetValue 0x0058d2b0); returns true

#include "Interlocked.h"

#pragma optimize("t", on)

#include "CXStr.h"
template<> void ArrayClass2<CXMLSOMCursor>::CXMLSOMNode_resizeHashTable(int);   // 0x00591cb0: name chosen for this project (not attested)

struct CParamGauge;

#include "CXMLSOMNode.h"   // the real class

// the 8-byte array element (CXMLSOMCursor: the node pointer + the index) -- the file's view for the look-alikes below
// Left on purpose (measured): Cursor_g is CXMLSOMCursor (a cursor (the node pointer + the child index)) in this file's own form; as CXMLSOMCursor (its header's fields at
// the same offsets) the file does not compile (C2440: 'initializing' : cannot convert from 'class CXMLSOMNodePtr' to 'class CXMLSOMNode *').
// It also carries inline member bodies (with their dead-read knobs) that this function's code expands.
struct Cursor_g {
    CXMLSOMNode* Node;
    int ChildIdx;
    // 0x00592430's body is CXMLSOMCursor::operator= below (the real name)
    Cursor_g& operator=(const Cursor_g& other);   // 0x0058b990's body (CXMLSOMNodePtr::operator=), inline below
};
inline Cursor_g& Cursor_g::operator=(const Cursor_g& other)   // 0x0058b990's body
{
    Cursor_g* source = (Cursor_g*)&other;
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
                    obj2->CXMLSOMNode::~CXMLSOMNode();   // 0x004023da (qualified: a direct call)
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
// 0x00592430 under its real name, defined inline here with the view's body and knob, so this
// file's out-of-line copy is ??4CXMLSOMCursor@@QAEAAV0@ABV0@@Z and loses by name to the ordinary definer 0x00592430
inline CXMLSOMCursor& CXMLSOMCursor::operator=(const CXMLSOMCursor& other)   // 0x00592430
{
    int du = ((const char*)this)[0] + ((const char*)this)[1] + ((const char*)this)[2] + ((const char*)this)[3] + ((const char*)this)[4] + ((const char*)this)[5] + ((const char*)this)[6] + ((const char*)this)[7] + ((const char*)this)[8] + ((const char*)this)[9] + ((const char*)this)[10] + ((const char*)this)[11] + ((const char*)this)[12] + ((const char*)this)[13] + ((const char*)this)[14] + ((const char*)this)[15] + ((const char*)this)[16] + ((const char*)this)[17];   // inline-cost knob (dead reads, DCE'd), as the view had it
    *(Cursor_g*)this = *(const Cursor_g*)&other;   // 0x0058b990
    ChildIdx = other.ChildIdx;
    return *this;
}

// Left on purpose (measured): Hash_g is this function's form of its class's ArrayClass2<CXMLSOMCursor> member (the saved cursors) for
// a second copy of 0x00592490's body. The main uses two: GetElementRefIdx 0x00592490 below (a file-local specialization with its own dead-read
// knob) and this const accessor with a different knob (MergeGuard1_g's / MergeGuard3_g's source fetch), whose out-of-line copy
// ?GetElementRefIdx@Hash_g@@QBEPAHH@Z compiler_generated.txt folds onto 0x00592490. With these sites on the
// GetElementRefIdx 0x00592490 instead (Hash_g on ArrayClass2<CXMLSOMCursor>, its fold line, name_va.txt row and dedefine row dropped) the link
// gives 0 of 4.
struct Hash_g {
    int PageSize;
    int PageMask;          // +0x04
    int PageShift;         // +0x08
    CXMLSOMCursor** Pages;
    int Count;
    int PageCount;
    char Valid;
    inline int* GetElementRefIdx(int idx) const   // 0x00592490; the same body, const (MergeGuard1_g's source fetch; its own knob): a call in the main's ~MergeGuard1_g site, inline in its copy
    {
        int ds = ((const char*)this)[0] + ((const char*)this)[1] + ((const char*)this)[2] + ((const char*)this)[3] + ((const char*)this)[4] + ((const char*)this)[5] + ((const char*)this)[6] + ((const char*)this)[7] + ((const char*)this)[8] + ((const char*)this)[9] + ((const char*)this)[10] + ((const char*)this)[11] + ((const char*)this)[12] + ((const char*)this)[13] + ((const char*)this)[14] + ((const char*)this)[15] + ((const char*)this)[16] + ((const char*)this)[17];   // inline-cost knob (dead reads, DCE'd): see the clear's
        return (int*)&Pages[idx >> PageShift][PageMask & idx];
    }
};
// 0x00591cb0: name chosen for this project (not attested)
template<> inline void ArrayClass2<CXMLSOMCursor>::CXMLSOMNode_resizeHashTable(int n)   // 0x00591cb0
{
    int dq = ((const char*)this)[0] + ((const char*)this)[1] + ((const char*)this)[2] + ((const char*)this)[3] + ((const char*)this)[4] + ((const char*)this)[5] + ((const char*)this)[6] + ((const char*)this)[7] + ((const char*)this)[8] + ((const char*)this)[9] + ((const char*)this)[10] + ((const char*)this)[11] + ((const char*)this)[12] + ((const char*)this)[13] + ((const char*)this)[14] + ((const char*)this)[15] + ((const char*)this)[16] + ((const char*)this)[17] + ((const char*)this)[18] + ((const char*)this)[19];   // inline-cost knob (dead reads, DCE'd): with the clear 20, the const fetch 18, the fetch 18, the cursor 18 and MergeGuard1_g's ctor 64, the main calls the clear (sites 1-2), both fetches and the cursor assign at all three guard sites, as the original, while each out-of-line guard dtor (0x005b2ef0) inlines them
    ((ArrayClass2<CXMLSOMCursor>*)this)->Assure(n);   // 0x00592130
    if (((Hash_g*)this)->Pages)
        ((Hash_g*)this)->Count = n;
}
// 0x00592490 under its real name, the view's body and knob as a file-local specialization (direct casts,
// no local), so this file's out-of-line copy is 0x00592490's ?GetElementRefIdx@?$ArrayClass2@VCXMLSOMCursor@@@@QBEAAVCXMLSOMCursor@@H@Z; the
// look-alike above keeps its own name (the measured note above)
template<> inline CXMLSOMCursor& ArrayClass2<CXMLSOMCursor>::GetElementRefIdx(int idx) const   // 0x00592490
{
    int df = ((const char*)this)[0] + ((const char*)this)[1] + ((const char*)this)[2] + ((const char*)this)[3] + ((const char*)this)[4] + ((const char*)this)[5] + ((const char*)this)[6] + ((const char*)this)[7] + ((const char*)this)[8] + ((const char*)this)[9] + ((const char*)this)[10] + ((const char*)this)[11] + ((const char*)this)[12] + ((const char*)this)[13] + ((const char*)this)[14] + ((const char*)this)[15] + ((const char*)this)[16] + ((const char*)this)[17];   // inline-cost knob (dead reads, DCE'd): see the clear's
    return ((Hash_g*)this)->Pages[idx >> ((Hash_g*)this)->PageShift][((Hash_g*)this)->PageMask & idx];
}



// the draw members' vtable: CParamClass's virtuals in slot order (CParamGaugeDrawTemplate's / CParamRGB's addresses)
struct DrawTmpl_g {
    virtual ~DrawTmpl_g();                              // slot 0: the deleting dtors 0x005b5370 / 0x0059d890
    virtual int  GetStreamSize();                       // slot 1: 0x005b5400 / 0x005b26e0
    virtual void ReadFromStream(CMemoryStream&);        // slot 2: 0x005b5410 / 0x005b26f0
    virtual void WriteToStream(CMemoryStream&);         // slot 3: 0x005b5490 / 0x005b2750
    virtual bool ReadFromXMLSOM(CXMLSOMDocument&);      // slot 4: 0x005b5510 / 0x005b27b0
    virtual bool WriteToXMLSOM(CXMLSOMDocument& e);     // slot 5: 0x005b56b0 / 0x005b2840
};


// Left on purpose (measured): this file keeps its own declaration of CParamGauge. Its three draw members
// are DrawTmpl_g (the vtable, WriteToXMLSOM its slot 5) with pads, and its saved cursors Hash_g (see its note): as
// CParamGaugeDrawTemplate / CParamRGB members this function compiles to 1072 bytes with a 0x14 frame (eqgame: 1104, 0xC) and makes
// a ??4Cursor_g copy. Member names as CParamGauge.h.
struct CParamGauge : CParamControl {   // the real class, this file's layout view (CParamControl is 0xE8 bytes)
    DrawTmpl_g GaugeDrawTemplate;                // +0xE8 (CParamGaugeDrawTemplate)
    char padEC[0x120 - (0xe8 + 4)];
    int EQType;                                  // +0x120
    DrawTmpl_g FillTint;                         // +0x124 (CParamRGB)
    char pad128[0x154 - (0x124 + 4)];
    bool DrawLinesFill;                          // +0x154
    DrawTmpl_g LinesFillTint;                    // +0x158 (CParamRGB)
    char pad15C[0x188 - (0x158 + 4)];
    int TextOffsetX, TextOffsetY, GaugeOffsetX, GaugeOffsetY;   // +0x188..+0x194
    Hash_g SavedCursors;                         // +0x198
    virtual bool WriteToXMLSOM(CXMLSOMDocument& doc);   // 0x005bd470 slot 5
};

// block 2: the ctor does the reverse merge (the EH state is raised only after it completes)
// Left on purpose: MergeGuard2_g is one of this function's local copies of the XML cursor-stack guard (CXMLSOMCursorSave's job: the
// document's cursor stack saved, then copied back at scope end); each guard here expands its own ctor / dtor body inline,
// with its own dead-read knob, which no single class gives (CXMLSOMCursorSave.h declares only the out-of-line dtor 0x0058c480).
struct MergeGuard2_g {
    Hash_g* source;
    CXMLSOMDocumentBase* elem;
    MergeGuard2_g(Hash_g* s, CXMLSOMDocumentBase* e) : source(s), elem(e) {
        Hash_g* dst = source;
        Hash_g* src = (Hash_g*)&elem->CursorStack;
        if (dst != src) {
            ((ArrayClass2<CXMLSOMCursor>*)(dst))->CXMLSOMNode_resizeHashTable(0);
            int n = src->Count;
            if (n != 0) {
                ((ArrayClass2<CXMLSOMCursor>*)(dst))->Assure(n);   // 0x00592130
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
    }
    ~MergeGuard2_g() {
        Hash_g* s2 = source;   // 0x00592040's body (the generic array-assign form) written in the dtor: the out-of-line copy is the binary's 0x005b2ef0
        Hash_g* d2 = (Hash_g*)&elem->CursorStack;
        if (d2 != s2) {
            ((ArrayClass2<CXMLSOMCursor>*)(d2))->CXMLSOMNode_resizeHashTable(0);   // 0x00591cb0's body: Assure(0) + the count reset (a call in the main, inline in the copy)
            if (s2->Count != 0) {
                ((ArrayClass2<CXMLSOMCursor>*)(d2))->Assure(s2->Count);   // 0x00592130
                if (d2->Valid != 0) {
                    int i = 0;
                    if (s2->Count > 0) {
                        do {
                            *(CXMLSOMCursor*)((int*)&(((ArrayClass2<CXMLSOMCursor>*)d2)->GetElementRefIdx(i))) = *(CXMLSOMCursor*)((int*)&(((ArrayClass2<CXMLSOMCursor>*)s2)->GetElementRefIdx(i)));   // 0x00592490 (2), 0x00592430: calls in the main, inline in the copy
                            i++;
                        } while (i < s2->Count);
                    }
                }
                d2->Count = s2->Count;
            }
        }
    }
};

// block 3: same ctor-merge as block 2, but the dtor has 0x00591cb0's body written out
// Left on purpose: MergeGuard3_g is a local helper of this CParam function for its class's ArrayClass2<CXMLSOMCursor> member (the saved cursors), used around 0x00592490; it goes with that function's own conversion (XML family work).
struct MergeGuard3_g {
    Hash_g* source;
    CXMLSOMDocumentBase* elem;
    MergeGuard3_g(Hash_g* s, CXMLSOMDocumentBase* e) : source(s), elem(e) {
        Hash_g* dst = source;
        Hash_g* src = (Hash_g*)&elem->CursorStack;
        if (dst != src) {
            ((ArrayClass2<CXMLSOMCursor>*)(dst))->CXMLSOMNode_resizeHashTable(0);
            int n = src->Count;
            if (n != 0) {
                ((ArrayClass2<CXMLSOMCursor>*)(dst))->Assure(n);   // 0x00592130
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
    }
    ~MergeGuard3_g() {
        Hash_g* s2 = source;   // 0x00592040's body (the generic array-assign form) written in the dtor: the out-of-line copy is the binary's 0x005b2ef0
        Hash_g* d2 = (Hash_g*)&elem->CursorStack;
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
                            *(CXMLSOMCursor*)((const Hash_g*)d2)->GetElementRefIdx(i) = *(CXMLSOMCursor*)((const Hash_g*)s2)->GetElementRefIdx(i);   // 0x00592490 (2), 0x00592430: calls in the main, inline in the copy
                            i++;
                        } while (i < s2->Count);
                    }
                }
                d2->Count = s2->Count;
            }
        }
    }
};

// Left on purpose: MergeGuard1_g is a local helper of this CParam function for its class's ArrayClass2<CXMLSOMCursor> member (the saved cursors), used around 0x00592490; it goes with that function's own conversion (XML family work).
struct MergeGuard1_g {
    Hash_g* source;
    CXMLSOMDocumentBase* elem;
    MergeGuard1_g(CParamGauge* host, CXMLSOMDocumentBase* e);
    ~MergeGuard1_g() {
        Hash_g* s2 = source;   // 0x00592040's body (the generic array-assign form) written in the dtor: the out-of-line copy is the binary's 0x005b2ef0
        Hash_g* d2 = (Hash_g*)&elem->CursorStack;
        if (d2 != s2) {
            ((ArrayClass2<CXMLSOMCursor>*)(d2))->CXMLSOMNode_resizeHashTable(0);   // 0x00591cb0's body: Assure(0) + the count reset (a call in the main, inline in the copy)
            if (s2->Count != 0) {
                ((ArrayClass2<CXMLSOMCursor>*)(d2))->Assure(s2->Count);   // 0x00592130
                if (d2->Valid != 0) {
                    int i = 0;
                    if (s2->Count > 0) {
                        do {
                            *(CXMLSOMCursor*)((const Hash_g*)d2)->GetElementRefIdx(i) = *(CXMLSOMCursor*)((const Hash_g*)s2)->GetElementRefIdx(i);   // 0x00592490 (2), 0x00592430: calls in the main, inline in the copy
                            i++;
                        } while (i < s2->Count);
                    }
                }
                d2->Count = s2->Count;
            }
        }
    }
};

inline MergeGuard1_g::MergeGuard1_g(CParamGauge* host, CXMLSOMDocumentBase* e)
    : source(&host->SavedCursors), elem(e)
{
    int d1 = ((const char*)this)[0] + ((const char*)this)[1] + ((const char*)this)[2] + ((const char*)this)[3] + ((const char*)this)[4] + ((const char*)this)[5] + ((const char*)this)[6] + ((const char*)this)[7] + ((const char*)this)[8] + ((const char*)this)[9] + ((const char*)this)[10] + ((const char*)this)[11] + ((const char*)this)[12] + ((const char*)this)[13] + ((const char*)this)[14] + ((const char*)this)[15] + ((const char*)this)[16] + ((const char*)this)[17] + ((const char*)this)[18] + ((const char*)this)[19] + ((const char*)this)[20] + ((const char*)this)[21] + ((const char*)this)[22] + ((const char*)this)[23] + ((const char*)this)[24] + ((const char*)this)[25] + ((const char*)this)[26] + ((const char*)this)[27] + ((const char*)this)[28] + ((const char*)this)[29] + ((const char*)this)[30] + ((const char*)this)[31] + ((const char*)this)[32] + ((const char*)this)[33] + ((const char*)this)[34] + ((const char*)this)[35] + ((const char*)this)[36] + ((const char*)this)[37] + ((const char*)this)[38] + ((const char*)this)[39] + ((const char*)this)[40] + ((const char*)this)[41] + ((const char*)this)[42] + ((const char*)this)[43] + ((const char*)this)[44] + ((const char*)this)[45] + ((const char*)this)[46] + ((const char*)this)[47] + ((const char*)this)[48] + ((const char*)this)[49] + ((const char*)this)[50] + ((const char*)this)[51] + ((const char*)this)[52] + ((const char*)this)[53] + ((const char*)this)[54] + ((const char*)this)[55] + ((const char*)this)[56] + ((const char*)this)[57] + ((const char*)this)[58] + ((const char*)this)[59] + ((const char*)this)[60] + ((const char*)this)[61] + ((const char*)this)[62] + ((const char*)this)[63];   // inline-cost knob (dead reads, DCE'd; only the main inlines this ctor): see the clear's
    ((ArrayClass2<CXMLSOMCursor>*)(source))->operator=(*(ArrayClass2<CXMLSOMCursor>*)((Hash_g*)&e->CursorStack));   // 0x00592040
}

// Left on purpose (measured): the document is cast to CXMLSOMDocumentBase* at each use; with CXMLSOMDocument.h in this
// file (in place of CXMLSOMDocumentBase.h, or added after CXStr.h, the casts kept) the build reads 0 of 4.
bool CParamGauge::WriteToXMLSOM(CXMLSOMDocument& doc)   // 0x005bd470
{
    CXMLSOMNode** item;
    CParamControl::WriteToXMLSOM(doc); // 0x005bae30

    // --- GaugeDrawTemplate ---
    {
        MergeGuard1_g g(this, (CXMLSOMDocumentBase*)&doc);
        ((CXMLSOMDocumentBase*)&doc)->CursorNewChild();   // 0x0058b550
        {
            // Left on purpose (measured): the cursor's node read through the cursor's address as CXMLSOMNode** (its first word);
            // as CXMLSOMCursor* (cursor->Node.Node) the object's first code section is 1120 bytes, not 1104.
            item = (CXMLSOMNode**)&((CXMLSOMDocumentBase*)&doc)->Cursor();   // 0x0058b510 (definer returns CXMLSOMCursor&)
            if (*item == 0) {
                CXMLSOMNode* o = (CXMLSOMNode*)CXMLSOMNode::operator new(0x50);   // 0x00591b00 (the definer, CXMLSOMNode::operator new)
                if (o != 0) o = (CXMLSOMNode*)&o->CXMLSOMNode::CXMLSOMNode();   // 0x0058b490 (the definer's CXMLSOMNode constructor, called explicitly)
                else o = 0;
                *item = o;
                o->RefCount = 1;
            }
            CXMLSOMNode* p = *item;
            ((CXStr*)(&p->Name))->operator=("GaugeDrawTemplate"); // 0x00576190; 0x0062ba24
        }
        GaugeDrawTemplate.WriteToXMLSOM(doc);   // vtable slot 5 (CParamGaugeDrawTemplate::WriteToXMLSOM 0x005b56b0)
    }
    ((CXMLSOMDocumentBase*)&doc)->SetValue(CXStr("EQType"), EQType); // 0x0058d2b0; 0x0062bf74

    // --- FillTint ---
    {
        MergeGuard2_g g(&SavedCursors, (CXMLSOMDocumentBase*)&doc);
        ((CXMLSOMDocumentBase*)&doc)->CursorNewChild();   // 0x0058b550
        {
            item = (CXMLSOMNode**)&((CXMLSOMDocumentBase*)&doc)->Cursor();   // 0x0058b510 (definer returns CXMLSOMCursor&)   // Left on purpose (measured, see the note above)
            if (*item == 0) {
                CXMLSOMNode* o = (CXMLSOMNode*)CXMLSOMNode::operator new(0x50);   // 0x00591b00 (the definer, CXMLSOMNode::operator new)
                if (o != 0) o = (CXMLSOMNode*)&o->CXMLSOMNode::CXMLSOMNode();   // 0x0058b490 (the definer's CXMLSOMNode constructor, called explicitly)
                else o = 0;
                *item = o;
                o->RefCount = 1;
            }
            CXMLSOMNode* p = *item;
            ((CXStr*)(&p->Name))->operator=("FillTint"); // 0x00576190; 0x0062bf68
        }
        FillTint.WriteToXMLSOM(doc);   // vtable slot 5 (CParamRGB::WriteToXMLSOM 0x005b2840)
    }
    ((CXMLSOMDocumentBase*)&doc)->SetValue(CXStr("DrawLinesFill"), DrawLinesFill); // 0x0058d370; 0x0062bf58

    // --- LinesFillTint ---
    {
        MergeGuard3_g g(&SavedCursors, (CXMLSOMDocumentBase*)&doc);
        ((CXMLSOMDocumentBase*)&doc)->CursorNewChild();   // 0x0058b550
        {
            item = (CXMLSOMNode**)&((CXMLSOMDocumentBase*)&doc)->Cursor();   // 0x0058b510 (definer returns CXMLSOMCursor&)   // Left on purpose (measured, see the note above)
            if (*item == 0) {
                CXMLSOMNode* o = (CXMLSOMNode*)CXMLSOMNode::operator new(0x50);   // 0x00591b00 (the definer, CXMLSOMNode::operator new)
                if (o != 0) o = (CXMLSOMNode*)&o->CXMLSOMNode::CXMLSOMNode();   // 0x0058b490 (the definer's CXMLSOMNode constructor, called explicitly)
                else o = 0;
                *item = o;
                o->RefCount = 1;
            }
            CXMLSOMNode* p = *item;
            ((CXStr*)(&p->Name))->operator=("LinesFillTint"); // 0x00576190; 0x0062bf48
        }
        LinesFillTint.WriteToXMLSOM(doc);   // vtable slot 5 (CParamRGB::WriteToXMLSOM 0x005b2840)
    }

    ((CXMLSOMDocumentBase*)&doc)->SetValue(CXStr("TextOffsetX"), TextOffsetX); // 0x0058d2b0; 0x0062bf3c
    ((CXMLSOMDocumentBase*)&doc)->SetValue(CXStr("TextOffsetY"), TextOffsetY); // 0x0058d2b0; 0x0062bf30
    ((CXMLSOMDocumentBase*)&doc)->SetValue(CXStr("GaugeOffsetX"), GaugeOffsetX); // 0x0058d2b0; 0x0062bf20
    ((CXMLSOMDocumentBase*)&doc)->SetValue(CXStr("GaugeOffsetY"), GaugeOffsetY); // 0x0058d2b0; 0x0062bf10

    return 1;
}
