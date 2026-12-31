class CXMLSOMDocument;   // the virtual document parameter (CXMLData.h)
#include "CParamGauge.h"
#include "CParamControl.h"
// 0x005bcf50 CParamGauge::ReadFromXMLSOM (Mac, MMOBUGS EQClasses.h:3203): reads the CParamControl part
// (CParamControl::ReadFromXMLSOM 0x005bad10); then, each time with the document's cursor stack saved in SavedCursors (a guard; copied
// back at scope end, its dtor's out-of-line copy 0x005b2ef0), steps through the child nodes (CursorPush 0x0058bbd0,
// CursorNextSibling 0x0058bdd0) and reads the first "GaugeDrawTemplate" element (CParamGaugeDrawTemplate::ReadFromXMLSOM 0x005b5510);
// EQType (CXMLSOMDocumentBase::GetValue 0x0058c8a0); the first "FillTint" (CParamRGB::ReadFromXMLSOM 0x005b27b0); DrawLinesFill
// (GetValue 0x0058c990); the first "LinesFillTint"; then the text and gauge offsets (GetValue 0x0058c8a0); returns true



#pragma optimize("t", on)

#include "CXStr.h"
#include "CXMLSOMCursor.h"
#include "ArrayClass2.h"
template<> void ArrayClass2<CXMLSOMCursor>::CXMLSOMNode_resizeHashTable(int);   // 0x00591cb0: name chosen for this project (not attested)

#include "CXMLSOMNode.h"   // the real class
#include "CXMLSOMDocument.h"   // the document (its cursor members and CursorStack are CXMLSOMDocumentBase's)

// Left on purpose (measured): HashEntry carries the inline-cost knob wrapper NodeAssign 0x0058b990 (CXMLSOMNodePtr's assign behind dead
// reads); the copy loop's CXMLSOMCursor elements call it through a cast. Assigned directly (dst_el->Node = src_el->Node) the
// function is 1408 bytes, not 1312.
struct HashEntry {   // the 8-byte element (CXMLSOMCursor: the node pointer + the index)
    int Node;
    int ChildIdx;
    // the same assign behind an inline-cost knob (HtScopeC's): a call in the main's inlined ~HtScopeC, inline in its
    // out-of-line copy (0x005b2ef0)
    HashEntry& NodeAssign(const HashEntry& other)   // 0x0058b990
    {
        int dk = ((char*)this)[0] + ((char*)this)[1] + ((char*)this)[2] + ((char*)this)[3] + ((char*)this)[4] + ((char*)this)[5] + ((char*)this)[6] + ((char*)this)[7] + ((char*)this)[8] + ((char*)this)[9] + ((char*)this)[10] + ((char*)this)[11] + ((char*)this)[12] + ((char*)this)[13] + ((char*)this)[14] + ((char*)this)[15] + ((char*)this)[16] + ((char*)this)[17] + ((char*)this)[18] + ((char*)this)[19] + ((char*)this)[20] + ((char*)this)[21] + ((char*)this)[22] + ((char*)this)[23];   // inline-cost knob (dead reads, DCE'd)
        return (HashEntry&)(*(CXMLSOMNodePtr*)this = *(const CXMLSOMNodePtr*)&other);   // 0x0058b990
    }
    // the cursor assign (0x00592430's body, CXMLSOMCursor::operator=: the node assign inline + the index): a call in the
    // main's inlined ~HtScopeA / ~HtScopeB, inline in their out-of-line copies (0x005b2ef0)
    // 0x00592430's body is CXMLSOMCursor::operator= right after this struct
};
// 0x00592430 under its real name, at the in-class body's place, with the view's body and knob
inline CXMLSOMCursor& CXMLSOMCursor::operator=(const CXMLSOMCursor& other)   // 0x00592430
{
    int dw = ((char*)this)[0] + ((char*)this)[1] + ((char*)this)[2] + ((char*)this)[3] + ((char*)this)[4] + ((char*)this)[5] + ((char*)this)[6] + ((char*)this)[7] + ((char*)this)[8] + ((char*)this)[9] + ((char*)this)[10] + ((char*)this)[11] + ((char*)this)[12] + ((char*)this)[13] + ((char*)this)[14] + ((char*)this)[15] + ((char*)this)[16] + ((char*)this)[17] + ((char*)this)[18] + ((char*)this)[19] + ((char*)this)[20] + ((char*)this)[21] + ((char*)this)[22] + ((char*)this)[23] + ((char*)this)[24] + ((char*)this)[25] + ((char*)this)[26] + ((char*)this)[27] + ((char*)this)[28] + ((char*)this)[29] + ((char*)this)[30] + ((char*)this)[31] + ((char*)this)[32] + ((char*)this)[33] + ((char*)this)[34] + ((char*)this)[35] + ((char*)this)[36] + ((char*)this)[37] + ((char*)this)[38] + ((char*)this)[39] + ((char*)this)[40] + ((char*)this)[41] + ((char*)this)[42] + ((char*)this)[43] + ((char*)this)[44] + ((char*)this)[45] + ((char*)this)[46] + ((char*)this)[47];
    Node = other.Node;   // 0x0058b990
    ChildIdx = other.ChildIdx;
    return *this;
}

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

// 0x00591cb0: name chosen for this project (not attested)
template<> inline void ArrayClass2<CXMLSOMCursor>::CXMLSOMNode_resizeHashTable(int n)   // 0x00591cb0
{
    int dk = ((char*)this)[0] + ((char*)this)[1] + ((char*)this)[2] + ((char*)this)[3] + ((char*)this)[4] + ((char*)this)[5] + ((char*)this)[6] + ((char*)this)[7] + ((char*)this)[8] + ((char*)this)[9] + ((char*)this)[10] + ((char*)this)[11] + ((char*)this)[12] + ((char*)this)[13] + ((char*)this)[14] + ((char*)this)[15] + ((char*)this)[16] + ((char*)this)[17] + ((char*)this)[18] + ((char*)this)[19] + ((char*)this)[20] + ((char*)this)[21] + ((char*)this)[22] + ((char*)this)[23] + ((char*)this)[24] + ((char*)this)[25] + ((char*)this)[26] + ((char*)this)[27] + ((char*)this)[28] + ((char*)this)[29] + ((char*)this)[30] + ((char*)this)[31] + ((char*)this)[32] + ((char*)this)[33] + ((char*)this)[34] + ((char*)this)[35] + ((char*)this)[36] + ((char*)this)[37] + ((char*)this)[38] + ((char*)this)[39] + ((char*)this)[40] + ((char*)this)[41] + ((char*)this)[42] + ((char*)this)[43] + ((char*)this)[44] + ((char*)this)[45] + ((char*)this)[46] + ((char*)this)[47];   // inline-cost knob (dead reads, DCE'd)
    Assure(n);   // 0x00592130
    if (Pages != 0) {
        Count = n;
    }
}
// 0x00592490 under its real name, the view's body and knob as a file-local specialization
// (a call in the main's inlined ~HtScopeA / ~HtScopeB, inline in their copies), so this file's out-of-line copy is 0x00592490's ?GetElementRefIdx@?$ArrayClass2@VCXMLSOMCursor@@@@QBEAAVCXMLSOMCursor@@H@Z
template<> inline CXMLSOMCursor& ArrayClass2<CXMLSOMCursor>::GetElementRefIdx(int i) const   // 0x00592490
{
    int df = ((char*)this)[0] + ((char*)this)[1] + ((char*)this)[2] + ((char*)this)[3] + ((char*)this)[4] + ((char*)this)[5] + ((char*)this)[6] + ((char*)this)[7] + ((char*)this)[8] + ((char*)this)[9] + ((char*)this)[10] + ((char*)this)[11] + ((char*)this)[12] + ((char*)this)[13] + ((char*)this)[14] + ((char*)this)[15] + ((char*)this)[16] + ((char*)this)[17] + ((char*)this)[18] + ((char*)this)[19] + ((char*)this)[20] + ((char*)this)[21] + ((char*)this)[22] + ((char*)this)[23] + ((char*)this)[24] + ((char*)this)[25] + ((char*)this)[26] + ((char*)this)[27] + ((char*)this)[28] + ((char*)this)[29] + ((char*)this)[30] + ((char*)this)[31] + ((char*)this)[32] + ((char*)this)[33] + ((char*)this)[34] + ((char*)this)[35] + ((char*)this)[36] + ((char*)this)[37] + ((char*)this)[38] + ((char*)this)[39] + ((char*)this)[40] + ((char*)this)[41] + ((char*)this)[42] + ((char*)this)[43] + ((char*)this)[44] + ((char*)this)[45] + ((char*)this)[46] + ((char*)this)[47];   // inline-cost knob (dead reads, DCE'd)
    return Pages[i >> PageShift][PageMask & i];
}

// ---- site 1: dtor clears via the 0x00591cb0 wrapper, copies items via getItem calls
// Left on purpose: HtScopeA is one of this function's local copies of the XML cursor-stack guard (CXMLSOMCursorSave's job: the
// document's cursor stack saved, then copied back at scope end); each guard here expands its own ctor / dtor body inline,
// with its own dead-read knob, which no single class gives (CXMLSOMCursorSave.h declares only the out-of-line dtor 0x0058c480).
struct HtScopeA {
    ArrayClass2<CXMLSOMCursor>* source;    // +0
    CXMLSOMDocumentBase* doc;       // +4
    HtScopeA(ArrayClass2<CXMLSOMCursor>* s, CXMLSOMDocumentBase* d) : source(s), doc(d) { source->operator=(*(&doc->CursorStack)); }   // 0x00592040
    ~HtScopeA() {
        int dd = ((char*)this)[0] + ((char*)this)[1] + ((char*)this)[2] + ((char*)this)[3] + ((char*)this)[4] + ((char*)this)[5] + ((char*)this)[6] + ((char*)this)[7] + ((char*)this)[8] + ((char*)this)[9] + ((char*)this)[10] + ((char*)this)[11] + ((char*)this)[12] + ((char*)this)[13] + ((char*)this)[14] + ((char*)this)[15] + ((char*)this)[16] + ((char*)this)[17] + ((char*)this)[18] + ((char*)this)[19] + ((char*)this)[20] + ((char*)this)[21] + ((char*)this)[22] + ((char*)this)[23] + ((char*)this)[24] + ((char*)this)[25] + ((char*)this)[26] + ((char*)this)[27] + ((char*)this)[28] + ((char*)this)[29] + ((char*)this)[30] + ((char*)this)[31] + ((char*)this)[32] + ((char*)this)[33] + ((char*)this)[34] + ((char*)this)[35] + ((char*)this)[36] + ((char*)this)[37] + ((char*)this)[38] + ((char*)this)[39] + ((char*)this)[40] + ((char*)this)[41] + ((char*)this)[42] + ((char*)this)[43] + ((char*)this)[44] + ((char*)this)[45] + ((char*)this)[46] + ((char*)this)[47] + ((char*)this)[48] + ((char*)this)[49] + ((char*)this)[50] + ((char*)this)[51] + ((char*)this)[52] + ((char*)this)[53] + ((char*)this)[54] + ((char*)this)[55] + ((char*)this)[56] + ((char*)this)[57] + ((char*)this)[58] + ((char*)this)[59] + ((char*)this)[60] + ((char*)this)[61] + ((char*)this)[62] + ((char*)this)[63] + ((char*)this)[64] + ((char*)this)[65] + ((char*)this)[66] + ((char*)this)[67] + ((char*)this)[68] + ((char*)this)[69] + ((char*)this)[70] + ((char*)this)[71] + ((char*)this)[72] + ((char*)this)[73] + ((char*)this)[74] + ((char*)this)[75] + ((char*)this)[76] + ((char*)this)[77] + ((char*)this)[78] + ((char*)this)[79] + ((char*)this)[80] + ((char*)this)[81] + ((char*)this)[82] + ((char*)this)[83] + ((char*)this)[84] + ((char*)this)[85] + ((char*)this)[86] + ((char*)this)[87] + ((char*)this)[88] + ((char*)this)[89] + ((char*)this)[90] + ((char*)this)[91] + ((char*)this)[92] + ((char*)this)[93] + ((char*)this)[94] + ((char*)this)[95] + ((char*)this)[96] + ((char*)this)[97] + ((char*)this)[98] + ((char*)this)[99] + ((char*)this)[100] + ((char*)this)[101] + ((char*)this)[102] + ((char*)this)[103] + ((char*)this)[104] + ((char*)this)[105] + ((char*)this)[106] + ((char*)this)[107] + ((char*)this)[108] + ((char*)this)[109] + ((char*)this)[110] + ((char*)this)[111];   // inline-cost knob (dead reads, DCE'd)
        ArrayClass2<CXMLSOMCursor>* dst = (&doc->CursorStack);
        ArrayClass2<CXMLSOMCursor>* src = source;
        if (dst != src) {
            dst->CXMLSOMNode_resizeHashTable(0);   // 0x00591cb0's body (a call in the main, inline in the copy)
            int c = src->Count;
            if (c != 0) {
                dst->Assure(c);   // 0x00592130
                if (dst->Valid) {
                    int i = 0;
                    while (i < src->Count) {
                        *(CXMLSOMCursor*)&(dst->GetElementRefIdx(i)) = *(const CXMLSOMCursor*)&(src->GetElementRefIdx(i));   // 0x00592490's (2) / 0x00592430's bodies (calls in the main, inline in the copy)
                        i++;
                    }
                }
                dst->Count = src->Count;
            }
        }
    }
};

// ---- site 2: dtor clear written out inline (resize(0) + Pages test), items still by call
// Left on purpose: HtScopeB is one of this function's local copies of the XML cursor-stack guard (CXMLSOMCursorSave's job: the
// document's cursor stack saved, then copied back at scope end); each guard here expands its own ctor / dtor body inline,
// with its own dead-read knob, which no single class gives (CXMLSOMCursorSave.h declares only the out-of-line dtor 0x0058c480).
struct HtScopeB {
    ArrayClass2<CXMLSOMCursor>* source;
    CXMLSOMDocumentBase* doc;
    HtScopeB(ArrayClass2<CXMLSOMCursor>* s, CXMLSOMDocumentBase* d) : source(s), doc(d) { source->operator=(*(&doc->CursorStack)); }   // 0x00592040
    ~HtScopeB() {
        int dd = ((char*)this)[0] + ((char*)this)[1] + ((char*)this)[2] + ((char*)this)[3] + ((char*)this)[4] + ((char*)this)[5] + ((char*)this)[6] + ((char*)this)[7] + ((char*)this)[8] + ((char*)this)[9] + ((char*)this)[10] + ((char*)this)[11] + ((char*)this)[12] + ((char*)this)[13] + ((char*)this)[14] + ((char*)this)[15] + ((char*)this)[16] + ((char*)this)[17] + ((char*)this)[18] + ((char*)this)[19] + ((char*)this)[20] + ((char*)this)[21] + ((char*)this)[22] + ((char*)this)[23] + ((char*)this)[24] + ((char*)this)[25] + ((char*)this)[26] + ((char*)this)[27] + ((char*)this)[28] + ((char*)this)[29] + ((char*)this)[30] + ((char*)this)[31] + ((char*)this)[32] + ((char*)this)[33] + ((char*)this)[34] + ((char*)this)[35] + ((char*)this)[36] + ((char*)this)[37] + ((char*)this)[38] + ((char*)this)[39] + ((char*)this)[40] + ((char*)this)[41] + ((char*)this)[42] + ((char*)this)[43] + ((char*)this)[44] + ((char*)this)[45] + ((char*)this)[46] + ((char*)this)[47] + ((char*)this)[48] + ((char*)this)[49] + ((char*)this)[50] + ((char*)this)[51] + ((char*)this)[52] + ((char*)this)[53] + ((char*)this)[54] + ((char*)this)[55] + ((char*)this)[56] + ((char*)this)[57] + ((char*)this)[58] + ((char*)this)[59] + ((char*)this)[60] + ((char*)this)[61] + ((char*)this)[62] + ((char*)this)[63] + ((char*)this)[64] + ((char*)this)[65] + ((char*)this)[66] + ((char*)this)[67] + ((char*)this)[68] + ((char*)this)[69] + ((char*)this)[70] + ((char*)this)[71] + ((char*)this)[72] + ((char*)this)[73] + ((char*)this)[74] + ((char*)this)[75] + ((char*)this)[76] + ((char*)this)[77] + ((char*)this)[78] + ((char*)this)[79] + ((char*)this)[80] + ((char*)this)[81] + ((char*)this)[82] + ((char*)this)[83] + ((char*)this)[84] + ((char*)this)[85] + ((char*)this)[86] + ((char*)this)[87] + ((char*)this)[88] + ((char*)this)[89] + ((char*)this)[90] + ((char*)this)[91] + ((char*)this)[92] + ((char*)this)[93] + ((char*)this)[94] + ((char*)this)[95];   // inline-cost knob (dead reads, DCE'd)
        ArrayClass2<CXMLSOMCursor>* dst = (&doc->CursorStack);
        ArrayClass2<CXMLSOMCursor>* src = source;
        if (dst != src) {
            dst->Assure(0);   // 0x00592130
            if (dst->Pages != 0) dst->Count = 0;
            int c = src->Count;
            if (c != 0) {
                dst->Assure(c);   // 0x00592130
                if (dst->Valid) {
                    int i = 0;
                    while (i < src->Count) {
                        *(CXMLSOMCursor*)&(dst->GetElementRefIdx(i)) = *(const CXMLSOMCursor*)&(src->GetElementRefIdx(i));   // 0x00592490's (2) / 0x00592430's bodies (calls in the main, inline in the copy)
                        i++;
                    }
                }
                dst->Count = src->Count;
            }
        }
    }
};

// ---- site 3: ctor copies dest -> source written out in full; dtor inlines the item addressing
// Left on purpose: HtScopeC is this function's local copy of the XML cursor-stack copy guard (its ctor and dtor copy the document's
// +8 ArrayClass2<CXMLSOMCursor> and the class's one both ways), not a view of ArrayClass2: it reaches the arrays through the labelled
// view HashTbl, in the written-out forms this function's code needs; the guard class belongs to the XML family.
struct HtScopeC {
    ArrayClass2<CXMLSOMCursor>* source;
    CXMLSOMDocumentBase* doc;
    HtScopeC(ArrayClass2<CXMLSOMCursor>* s, CXMLSOMDocumentBase* d) : source(s), doc(d)
    {
        int dc = 0;   // inline-cost knob (dead reads, DCE'd)
        ArrayClass2<CXMLSOMCursor>* src = (&doc->CursorStack);
        ArrayClass2<CXMLSOMCursor>* dst = source;
        if (dst != src) {
            dst->CXMLSOMNode_resizeHashTable(0);
            int c = src->Count;
            if (c != 0) {
                dst->Assure(c);   // 0x00592130
                if (dst->Valid) {
                    int i = 0;
                    while (i < src->Count) {
                        dst->GetElementRefIdx(i).operator=(src->GetElementRefIdx(i));   // 0x00592490 (2), 0x00592430
                        i++;
                    }
                }
                dst->Count = src->Count;
            }
        }
    }
    ~HtScopeC() {
        ArrayClass2<CXMLSOMCursor>* dst = (&doc->CursorStack);
        ArrayClass2<CXMLSOMCursor>* src = source;
        if (dst != src) {
            dst->Assure(0);   // 0x00592130
            if (dst->Pages != 0) dst->Count = 0;
            int c = src->Count;
            if (c != 0) {
                dst->Assure(c);   // 0x00592130
                if (dst->Valid) {
                    int i = 0;
                    int k = 0;
                    while (i < src->Count) {
                        CXMLSOMCursor* src_el = &src->Pages[k >> src->PageShift][k & src->PageMask];
                        CXMLSOMCursor* dst_el = &dst->Pages[i >> dst->PageShift][dst->PageMask & i];
                        ((HashEntry*)dst_el)->NodeAssign(*(HashEntry*)src_el);   // 0x0058b990's body behind the knob wrapper (a call in the main, inline in the copy 0x005b2ef0)
                        dst_el->ChildIdx = src_el->ChildIdx;
                        i++;
                        k++;
                    }
                }
                dst->Count = src->Count;
            }
        }
    }
};


bool CParamGauge::ReadFromXMLSOM(CXMLSOMDocument& xmlDocument)   // 0x005bcf50
{
    int dm = ((char*)this)[0] + ((char*)this)[1] + ((char*)this)[2] + ((char*)this)[3] + ((char*)this)[4] + ((char*)this)[5] + ((char*)this)[6] + ((char*)this)[7] + ((char*)this)[8] + ((char*)this)[9] + ((char*)this)[10] + ((char*)this)[11] + ((char*)this)[12] + ((char*)this)[13] + ((char*)this)[14] + ((char*)this)[15] + ((char*)this)[16] + ((char*)this)[17] + ((char*)this)[18] + ((char*)this)[19] + ((char*)this)[20] + ((char*)this)[21] + ((char*)this)[22] + ((char*)this)[23] + ((char*)this)[24] + ((char*)this)[25] + ((char*)this)[26] + ((char*)this)[27] + ((char*)this)[28] + ((char*)this)[29] + ((char*)this)[30] + ((char*)this)[31];   // inline-budget knob (dead reads, DCE'd)
    CParamControl::ReadFromXMLSOM(xmlDocument); // 0x005bad10

    {
        HtScopeA guard(&SavedCursors, &xmlDocument);
        if (xmlDocument.CursorPush()) {   // 0x0058bbd0
            do {
                CXMLSOMCursor* cur = &xmlDocument.Cursor();   // 0x0058b510 (definer returns CXMLSOMCursor&)
                if (cur->Node.Node == 0) {
                    void* p = CXMLSOMNode::operator new(0x50);   // 0x00591b00 (the definer, CXMLSOMNode::operator new)
                    CXMLSOMNode* o = p ? &((CXMLSOMNode*)p)->CXMLSOMNode::CXMLSOMNode() : 0;   // 0x0058b490 (the definer's CXMLSOMNode constructor, called explicitly)
                    cur->Node.Node = o;
                    o->RefCount = 1;
                }
                CXMLSOMNode* n = cur->Node.Node;
                if (n->NodeType == 0) {
                    cur = &xmlDocument.Cursor();   // 0x0058b510 (definer returns CXMLSOMCursor&)
                    if (cur->Node.Node == 0) {
                        void* p = CXMLSOMNode::operator new(0x50);   // 0x00591b00 (the definer, CXMLSOMNode::operator new)
                        CXMLSOMNode* o = p ? &((CXMLSOMNode*)p)->CXMLSOMNode::CXMLSOMNode() : 0;   // 0x0058b490 (the definer's CXMLSOMNode constructor, called explicitly)
                        cur->Node.Node = o;
                        o->RefCount = 1;
                    }
                    n = cur->Node.Node;
                    if (n->Name.operator==((unsigned char*)("GaugeDrawTemplate"))) {   // 0x0062ba24
                        GaugeDrawTemplate.ReadFromXMLSOM(xmlDocument);
                        break;
                    }
                }
            } while (xmlDocument.CursorNextSibling());   // 0x0058bdd0
        }
    }
    xmlDocument.GetValue(CXStr("EQType"), EQType);   // 0x0058c8a0; 0x0062bf74

    {
        HtScopeB guard(&SavedCursors, &xmlDocument);
        if (xmlDocument.CursorPush()) {   // 0x0058bbd0
            do {
                CXMLSOMCursor* cur = &xmlDocument.Cursor();   // 0x0058b510 (definer returns CXMLSOMCursor&)
                if (cur->Node.Node == 0) {
                    void* p = CXMLSOMNode::operator new(0x50);   // 0x00591b00 (the definer, CXMLSOMNode::operator new)
                    CXMLSOMNode* o = p ? &((CXMLSOMNode*)p)->CXMLSOMNode::CXMLSOMNode() : 0;   // 0x0058b490 (the definer's CXMLSOMNode constructor, called explicitly)
                    cur->Node.Node = o;
                    o->RefCount = 1;
                }
                CXMLSOMNode* n = cur->Node.Node;
                if (n->NodeType == 0) {
                    cur = &xmlDocument.Cursor();   // 0x0058b510 (definer returns CXMLSOMCursor&)
                    if (cur->Node.Node == 0) {
                        void* p = CXMLSOMNode::operator new(0x50);   // 0x00591b00 (the definer, CXMLSOMNode::operator new)
                        CXMLSOMNode* o = p ? &((CXMLSOMNode*)p)->CXMLSOMNode::CXMLSOMNode() : 0;   // 0x0058b490 (the definer's CXMLSOMNode constructor, called explicitly)
                        cur->Node.Node = o;
                        o->RefCount = 1;
                    }
                    n = cur->Node.Node;
                    if (n->Name.operator==((unsigned char*)("FillTint"))) {   // 0x0062bf68
                        FillTint.ReadFromXMLSOM(xmlDocument);
                        break;
                    }
                }
            } while (xmlDocument.CursorNextSibling());   // 0x0058bdd0
        }
    }
    xmlDocument.GetValue(CXStr("DrawLinesFill"), DrawLinesFill);   // 0x0058c990; 0x0062bf58

    {
        HtScopeC guard(&SavedCursors, &xmlDocument);
        if (xmlDocument.CursorPush()) {   // 0x0058bbd0
            do {
                CXMLSOMCursor* cur = &xmlDocument.Cursor();   // 0x0058b510 (definer returns CXMLSOMCursor&)
                if (cur->Node.Node == 0) {
                    void* p = CXMLSOMNode::operator new(0x50);   // 0x00591b00 (the definer, CXMLSOMNode::operator new)
                    CXMLSOMNode* o = p ? &((CXMLSOMNode*)p)->CXMLSOMNode::CXMLSOMNode() : 0;   // 0x0058b490 (the definer's CXMLSOMNode constructor, called explicitly)
                    cur->Node.Node = o;
                    o->RefCount = 1;
                }
                CXMLSOMNode* n = cur->Node.Node;
                if (n->NodeType == 0) {
                    cur = &xmlDocument.Cursor();   // 0x0058b510 (definer returns CXMLSOMCursor&)
                    if (cur->Node.Node == 0) {
                        void* p = CXMLSOMNode::operator new(0x50);   // 0x00591b00 (the definer, CXMLSOMNode::operator new)
                        CXMLSOMNode* o = p ? &((CXMLSOMNode*)p)->CXMLSOMNode::CXMLSOMNode() : 0;   // 0x0058b490 (the definer's CXMLSOMNode constructor, called explicitly)
                        cur->Node.Node = o;
                        o->RefCount = 1;
                    }
                    n = cur->Node.Node;
                    if (n->Name.operator==((unsigned char*)("LinesFillTint"))) {   // 0x0062bf48
                        LinesFillTint.ReadFromXMLSOM(xmlDocument);
                        break;
                    }
                }
            } while (xmlDocument.CursorNextSibling());   // 0x0058bdd0
        }
    }
    xmlDocument.GetValue(CXStr("TextOffsetX"), TextOffsetX);   // 0x0058c8a0; 0x0062bf3c
    xmlDocument.GetValue(CXStr("TextOffsetY"), TextOffsetY);   // 0x0058c8a0; 0x0062bf30
    xmlDocument.GetValue(CXStr("GaugeOffsetX"), GaugeOffsetX);   // 0x0058c8a0; 0x0062bf20
    xmlDocument.GetValue(CXStr("GaugeOffsetY"), GaugeOffsetY);   // 0x0058c8a0; 0x0062bf10

    return true;
}
