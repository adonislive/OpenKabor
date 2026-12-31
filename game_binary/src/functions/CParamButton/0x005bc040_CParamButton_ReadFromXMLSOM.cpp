class CXMLSOMDocument;   // the virtual document parameter (CXMLData.h)
#include "CParamButton.h"
#include "CParamControl.h"
#include "Interlocked.h"
// 0x005bc040 CParamButton::ReadFromXMLSOM (Mac, MMOBUGS EQClasses.h:3077): reads the CParamControl part
// (CParamControl::ReadFromXMLSOM 0x005bad10), Style_Checkbox (CXMLSOMDocumentBase::GetValue 0x0058c990), RadioGroup and Text
// (GetValue 0x0058c700); then, each time with the document's cursor stack saved in SavedCursors (a guard; copied back at scope end,
// its dtor's out-of-line copy 0x005b2ef0), steps through the child nodes (CursorPush 0x0058bbd0, CursorNextSibling 0x0058bdd0) and
// reads the first "ButtonDrawTemplate" element (CParamButtonDrawTemplate::ReadFromXMLSOM 0x005b4e00); SoundPressed, SoundUp and
// SoundFlyby (GetValue 0x0058c700); then the first "DecalOffset" and "DecalSize" elements (CParamPoint::ReadFromXMLSOM 0x005b2990,
// CParamSize::ReadFromXMLSOM 0x005b2ae0); returns true

#pragma optimize("ty", on)



#include "CXStr.h"
#include "CXMLSOMCursor.h"
#include "ArrayClass2.h"
template<> void ArrayClass2<CXMLSOMCursor>::CXMLSOMNode_resizeHashTable(int);   // 0x00591cb0: name chosen for this project (not attested)

#include "CXMLSOMNode.h"   // the real class
#include "CXMLSOMDocument.h"   // the document (its cursor members and CursorStack are CXMLSOMDocumentBase's)

// Left on purpose (measured): the cursor / node reads go through int* (CXMLSOMNodePtr::operator-> inlined: the node made when missing with RefCount 1,
// then its NodeType and Name, CXMLSOMNode.h's +0x00 / +0x04 / +0x4C); typed (CXMLSOMCursor* / CXMLSOMNode*) the object's first code section is 1280 bytes, not 1296.
inline CXMLSOMNodePtr& CXMLSOMNodePtr::operator=(const CXMLSOMNodePtr& other)   // 0x0058b990 (the real member, file-local inline, with its knob)
{
    int dk = ((char*)this)[0] + ((char*)this)[1] + ((char*)this)[2] + ((char*)this)[3] + ((char*)this)[4] + ((char*)this)[5] + ((char*)this)[6] + ((char*)this)[7] + ((char*)this)[8] + ((char*)this)[9] + ((char*)this)[10] + ((char*)this)[11] + ((char*)this)[12] + ((char*)this)[13] + ((char*)this)[14] + ((char*)this)[15] + ((char*)this)[16] + ((char*)this)[17] + ((char*)this)[18] + ((char*)this)[19] + ((char*)this)[20] + ((char*)this)[21] + ((char*)this)[22] + ((char*)this)[23];   // inline-cost knob (dead reads, DCE'd)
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
// 0x00592430 under its real name, inline here with the view's body and knob, so this file's
// out-of-line copy is ??4CXMLSOMCursor@@QAEAAV0@ABV0@@Z and loses by name to the ordinary definer 0x00592430
inline CXMLSOMCursor& CXMLSOMCursor::operator=(const CXMLSOMCursor& other)   // 0x00592430
{
    int dw = ((char*)this)[0] + ((char*)this)[1] + ((char*)this)[2] + ((char*)this)[3] + ((char*)this)[4] + ((char*)this)[5] + ((char*)this)[6] + ((char*)this)[7] + ((char*)this)[8] + ((char*)this)[9] + ((char*)this)[10] + ((char*)this)[11] + ((char*)this)[12] + ((char*)this)[13] + ((char*)this)[14] + ((char*)this)[15] + ((char*)this)[16] + ((char*)this)[17] + ((char*)this)[18] + ((char*)this)[19] + ((char*)this)[20] + ((char*)this)[21] + ((char*)this)[22] + ((char*)this)[23] + ((char*)this)[24] + ((char*)this)[25] + ((char*)this)[26] + ((char*)this)[27] + ((char*)this)[28] + ((char*)this)[29] + ((char*)this)[30] + ((char*)this)[31] + ((char*)this)[32] + ((char*)this)[33] + ((char*)this)[34] + ((char*)this)[35] + ((char*)this)[36] + ((char*)this)[37] + ((char*)this)[38] + ((char*)this)[39] + ((char*)this)[40] + ((char*)this)[41] + ((char*)this)[42] + ((char*)this)[43] + ((char*)this)[44] + ((char*)this)[45] + ((char*)this)[46] + ((char*)this)[47];   // inline-cost knob (dead reads, DCE'd), as the view had it
    Node = other.Node;   // 0x0058b990
    ChildIdx = other.ChildIdx;
    return *this;
}


// 0x00591cb0: name chosen for this project (not attested)
template<> inline void ArrayClass2<CXMLSOMCursor>::CXMLSOMNode_resizeHashTable(int n)   // 0x00591cb0
{
    int dk = ((char*)this)[0] + ((char*)this)[1] + ((char*)this)[2] + ((char*)this)[3] + ((char*)this)[4] + ((char*)this)[5] + ((char*)this)[6] + ((char*)this)[7] + ((char*)this)[8] + ((char*)this)[9] + ((char*)this)[10] + ((char*)this)[11] + ((char*)this)[12] + ((char*)this)[13] + ((char*)this)[14] + ((char*)this)[15] + ((char*)this)[16] + ((char*)this)[17] + ((char*)this)[18] + ((char*)this)[19] + ((char*)this)[20] + ((char*)this)[21] + ((char*)this)[22] + ((char*)this)[23] + ((char*)this)[24] + ((char*)this)[25] + ((char*)this)[26] + ((char*)this)[27] + ((char*)this)[28] + ((char*)this)[29] + ((char*)this)[30] + ((char*)this)[31] + ((char*)this)[32] + ((char*)this)[33] + ((char*)this)[34] + ((char*)this)[35] + ((char*)this)[36] + ((char*)this)[37] + ((char*)this)[38] + ((char*)this)[39] + ((char*)this)[40] + ((char*)this)[41] + ((char*)this)[42] + ((char*)this)[43] + ((char*)this)[44] + ((char*)this)[45] + ((char*)this)[46] + ((char*)this)[47];   // inline-cost knob (dead reads, DCE'd)
    this->Assure(n);   // 0x00592130
    if (this->Pages != 0) {
        this->Count = n;
    }
}
// 0x00592490 under its real name, the view's body and knob as a file-local specialization
// (a call in the main's inlined ~BlockB, inline in its copy), so this file's out-of-line copy is 0x00592490's ?GetElementRefIdx@?$ArrayClass2@VCXMLSOMCursor@@@@QBEAAVCXMLSOMCursor@@H@Z
template<> inline CXMLSOMCursor& ArrayClass2<CXMLSOMCursor>::GetElementRefIdx(int i) const   // 0x00592490
{
    int df = ((char*)this)[0] + ((char*)this)[1] + ((char*)this)[2] + ((char*)this)[3] + ((char*)this)[4] + ((char*)this)[5] + ((char*)this)[6] + ((char*)this)[7] + ((char*)this)[8] + ((char*)this)[9] + ((char*)this)[10] + ((char*)this)[11] + ((char*)this)[12] + ((char*)this)[13] + ((char*)this)[14] + ((char*)this)[15] + ((char*)this)[16] + ((char*)this)[17] + ((char*)this)[18] + ((char*)this)[19] + ((char*)this)[20] + ((char*)this)[21] + ((char*)this)[22] + ((char*)this)[23] + ((char*)this)[24] + ((char*)this)[25] + ((char*)this)[26] + ((char*)this)[27] + ((char*)this)[28] + ((char*)this)[29] + ((char*)this)[30] + ((char*)this)[31] + ((char*)this)[32] + ((char*)this)[33] + ((char*)this)[34] + ((char*)this)[35] + ((char*)this)[36] + ((char*)this)[37] + ((char*)this)[38] + ((char*)this)[39] + ((char*)this)[40] + ((char*)this)[41] + ((char*)this)[42] + ((char*)this)[43] + ((char*)this)[44] + ((char*)this)[45] + ((char*)this)[46] + ((char*)this)[47];   // inline-cost knob (dead reads, DCE'd)
    return this->Pages[i >> this->PageShift][this->PageMask & i];
}




// The guards: members (ArrayClass2<CXMLSOMCursor>* source, CXMLSOMDocumentBase* doc), the document's array &doc->CursorStack; the
// ctor body uses the member source; &SavedCursors is written at the call sites (no named local)

// site 1: dtor MERGE-A -- Clear via 0x00591cb0, no if-pages
// Left on purpose: BlockA is one of this function's local copies of the XML cursor-stack guard (CXMLSOMCursorSave's job: the
// document's cursor stack saved, then copied back at scope end); each guard here expands its own ctor / dtor body inline,
// with its own dead-read knob, which no single class gives (CXMLSOMCursorSave.h declares only the out-of-line dtor 0x0058c480).
struct BlockA {
    ArrayClass2<CXMLSOMCursor>* source;   // +0
    CXMLSOMDocumentBase* doc;        // +4
    BlockA(ArrayClass2<CXMLSOMCursor>* s, CXMLSOMDocumentBase* d) : source(s), doc(d) { source->operator=(*(ArrayClass2<CXMLSOMCursor>*)((&doc->CursorStack))); }   // 0x00592040
    ~BlockA() {
        int dd = ((char*)this)[0] + ((char*)this)[1] + ((char*)this)[2] + ((char*)this)[3] + ((char*)this)[4] + ((char*)this)[5] + ((char*)this)[6] + ((char*)this)[7] + ((char*)this)[8] + ((char*)this)[9] + ((char*)this)[10] + ((char*)this)[11] + ((char*)this)[12] + ((char*)this)[13] + ((char*)this)[14] + ((char*)this)[15] + ((char*)this)[16] + ((char*)this)[17] + ((char*)this)[18] + ((char*)this)[19] + ((char*)this)[20] + ((char*)this)[21] + ((char*)this)[22] + ((char*)this)[23] + ((char*)this)[24] + ((char*)this)[25] + ((char*)this)[26] + ((char*)this)[27] + ((char*)this)[28] + ((char*)this)[29] + ((char*)this)[30] + ((char*)this)[31] + ((char*)this)[32] + ((char*)this)[33] + ((char*)this)[34] + ((char*)this)[35] + ((char*)this)[36] + ((char*)this)[37] + ((char*)this)[38] + ((char*)this)[39] + ((char*)this)[40] + ((char*)this)[41] + ((char*)this)[42] + ((char*)this)[43] + ((char*)this)[44] + ((char*)this)[45] + ((char*)this)[46] + ((char*)this)[47] + ((char*)this)[48] + ((char*)this)[49] + ((char*)this)[50] + ((char*)this)[51] + ((char*)this)[52] + ((char*)this)[53] + ((char*)this)[54] + ((char*)this)[55] + ((char*)this)[56] + ((char*)this)[57] + ((char*)this)[58] + ((char*)this)[59] + ((char*)this)[60] + ((char*)this)[61] + ((char*)this)[62] + ((char*)this)[63] + ((char*)this)[64] + ((char*)this)[65] + ((char*)this)[66] + ((char*)this)[67] + ((char*)this)[68] + ((char*)this)[69] + ((char*)this)[70] + ((char*)this)[71] + ((char*)this)[72] + ((char*)this)[73] + ((char*)this)[74] + ((char*)this)[75] + ((char*)this)[76] + ((char*)this)[77] + ((char*)this)[78] + ((char*)this)[79] + ((char*)this)[80] + ((char*)this)[81] + ((char*)this)[82] + ((char*)this)[83] + ((char*)this)[84] + ((char*)this)[85] + ((char*)this)[86] + ((char*)this)[87] + ((char*)this)[88] + ((char*)this)[89] + ((char*)this)[90] + ((char*)this)[91] + ((char*)this)[92] + ((char*)this)[93] + ((char*)this)[94] + ((char*)this)[95] + ((char*)this)[96] + ((char*)this)[97] + ((char*)this)[98] + ((char*)this)[99] + ((char*)this)[100] + ((char*)this)[101] + ((char*)this)[102] + ((char*)this)[103] + ((char*)this)[104] + ((char*)this)[105] + ((char*)this)[106] + ((char*)this)[107] + ((char*)this)[108] + ((char*)this)[109] + ((char*)this)[110] + ((char*)this)[111] + ((char*)this)[112] + ((char*)this)[113] + ((char*)this)[114] + ((char*)this)[115] + ((char*)this)[116] + ((char*)this)[117] + ((char*)this)[118] + ((char*)this)[119] + ((char*)this)[120] + ((char*)this)[121] + ((char*)this)[122] + ((char*)this)[123] + ((char*)this)[124] + ((char*)this)[125] + ((char*)this)[126] + ((char*)this)[127] + ((char*)this)[128] + ((char*)this)[129] + ((char*)this)[130] + ((char*)this)[131] + ((char*)this)[132] + ((char*)this)[133] + ((char*)this)[134] + ((char*)this)[135] + ((char*)this)[136] + ((char*)this)[137] + ((char*)this)[138] + ((char*)this)[139] + ((char*)this)[140] + ((char*)this)[141] + ((char*)this)[142] + ((char*)this)[143] + ((char*)this)[144] + ((char*)this)[145] + ((char*)this)[146] + ((char*)this)[147] + ((char*)this)[148] + ((char*)this)[149] + ((char*)this)[150] + ((char*)this)[151] + ((char*)this)[152] + ((char*)this)[153] + ((char*)this)[154] + ((char*)this)[155] + ((char*)this)[156] + ((char*)this)[157] + ((char*)this)[158] + ((char*)this)[159];   // inline-cost knob (dead reads, DCE'd)
        ArrayClass2<CXMLSOMCursor>* live = (&doc->CursorStack);
        ArrayClass2<CXMLSOMCursor>* src = source;
        if (live != src) {
            live->CXMLSOMNode_resizeHashTable(0);   // 0x00591cb0's body (a call in the main, inline in the copy)
            if (src->Count != 0) {
                live->Assure(src->Count);   // 0x00592130

                if (live->Valid) {
                    int i = 0;
                    if (src->Count > 0) {
                        do {
                            *(CXMLSOMCursor*)&(live->GetElementRefIdx(i)) = *(const CXMLSOMCursor*)&(src->GetElementRefIdx(i));   // 0x00592490's (2) / 0x00592430's bodies (calls in the main, inline in the copy)
                            i++;
                        } while (i < src->Count);
                    }
                }
                live->Count = src->Count;
            }
        }
    }
};

// site 2: dtor MERGE-B -- Resize0, HAS if-pages
// Left on purpose: BlockB is one of this function's local copies of the XML cursor-stack guard (CXMLSOMCursorSave's job: the
// document's cursor stack saved, then copied back at scope end); each guard here expands its own ctor / dtor body inline,
// with its own dead-read knob, which no single class gives (CXMLSOMCursorSave.h declares only the out-of-line dtor 0x0058c480).
struct BlockB {
    ArrayClass2<CXMLSOMCursor>* source;
    CXMLSOMDocumentBase* doc;
    BlockB(ArrayClass2<CXMLSOMCursor>* s, CXMLSOMDocumentBase* d) : source(s), doc(d) { source->operator=(*(ArrayClass2<CXMLSOMCursor>*)((&doc->CursorStack))); }   // 0x00592040
    ~BlockB() {
        int dd = ((char*)this)[0] + ((char*)this)[1] + ((char*)this)[2] + ((char*)this)[3] + ((char*)this)[4] + ((char*)this)[5] + ((char*)this)[6] + ((char*)this)[7] + ((char*)this)[8] + ((char*)this)[9] + ((char*)this)[10] + ((char*)this)[11] + ((char*)this)[12] + ((char*)this)[13] + ((char*)this)[14] + ((char*)this)[15] + ((char*)this)[16] + ((char*)this)[17] + ((char*)this)[18] + ((char*)this)[19] + ((char*)this)[20] + ((char*)this)[21] + ((char*)this)[22] + ((char*)this)[23] + ((char*)this)[24] + ((char*)this)[25] + ((char*)this)[26] + ((char*)this)[27] + ((char*)this)[28] + ((char*)this)[29] + ((char*)this)[30] + ((char*)this)[31] + ((char*)this)[32] + ((char*)this)[33] + ((char*)this)[34] + ((char*)this)[35] + ((char*)this)[36] + ((char*)this)[37] + ((char*)this)[38] + ((char*)this)[39] + ((char*)this)[40] + ((char*)this)[41] + ((char*)this)[42] + ((char*)this)[43] + ((char*)this)[44] + ((char*)this)[45] + ((char*)this)[46] + ((char*)this)[47] + ((char*)this)[48] + ((char*)this)[49] + ((char*)this)[50] + ((char*)this)[51] + ((char*)this)[52] + ((char*)this)[53] + ((char*)this)[54] + ((char*)this)[55] + ((char*)this)[56] + ((char*)this)[57] + ((char*)this)[58] + ((char*)this)[59] + ((char*)this)[60] + ((char*)this)[61] + ((char*)this)[62] + ((char*)this)[63] + ((char*)this)[64] + ((char*)this)[65] + ((char*)this)[66] + ((char*)this)[67] + ((char*)this)[68] + ((char*)this)[69] + ((char*)this)[70] + ((char*)this)[71] + ((char*)this)[72] + ((char*)this)[73] + ((char*)this)[74] + ((char*)this)[75] + ((char*)this)[76] + ((char*)this)[77] + ((char*)this)[78] + ((char*)this)[79] + ((char*)this)[80] + ((char*)this)[81] + ((char*)this)[82] + ((char*)this)[83] + ((char*)this)[84] + ((char*)this)[85] + ((char*)this)[86] + ((char*)this)[87] + ((char*)this)[88] + ((char*)this)[89] + ((char*)this)[90] + ((char*)this)[91] + ((char*)this)[92] + ((char*)this)[93] + ((char*)this)[94] + ((char*)this)[95];   // inline-cost knob (dead reads, DCE'd)
        ArrayClass2<CXMLSOMCursor>* live = (&doc->CursorStack);
        ArrayClass2<CXMLSOMCursor>* src = source;
        if (live != src) {
            live->Assure(0);   // 0x00592130
            if (live->Pages != 0) live->Count = 0;
            if (src->Count != 0) {
                live->Assure(src->Count);   // 0x00592130

                if (live->Valid) {
                    int i = 0;
                    if (src->Count > 0) {
                        do {
                            *(CXMLSOMCursor*)&(live->GetElementRefIdx(i)) = *(const CXMLSOMCursor*)&(src->GetElementRefIdx(i));   // 0x00592490's (2) / 0x00592430's bodies (calls in the main, inline in the copy)
                            i++;
                        } while (i < src->Count);
                    }
                }
                live->Count = src->Count;
            }
        }
    }
};

// site 3: ctor carries MERGE-B2 (dest=source, src=&doc->CursorStack, Clear, no if-pages);
//         dtor is MERGE-C (Resize0, HAS if-pages, INLINE copy)
// Left on purpose: BlockC is this function's local copy of the XML cursor-stack copy guard (its ctor and dtor copy the class's
// ArrayClass2<CXMLSOMCursor> and the document's CursorStack both ways), not a view of ArrayClass2: it reaches both arrays as
// ArrayClass2<CXMLSOMCursor> (the document's as &doc->CursorStack), in the written-out forms this function's code needs; the guard class belongs to the XML family.
struct BlockC {
    ArrayClass2<CXMLSOMCursor>* source;
    CXMLSOMDocumentBase* doc;
    BlockC(ArrayClass2<CXMLSOMCursor>* s, CXMLSOMDocumentBase* d) : source(s), doc(d)
    {
        int dc = ((char*)this)[0] + ((char*)this)[1] + ((char*)this)[2] + ((char*)this)[3] + ((char*)this)[4] + ((char*)this)[5] + ((char*)this)[6] + ((char*)this)[7] + ((char*)this)[8] + ((char*)this)[9] + ((char*)this)[10] + ((char*)this)[11] + ((char*)this)[12] + ((char*)this)[13] + ((char*)this)[14] + ((char*)this)[15] + ((char*)this)[16] + ((char*)this)[17] + ((char*)this)[18] + ((char*)this)[19] + ((char*)this)[20] + ((char*)this)[21] + ((char*)this)[22] + ((char*)this)[23] + ((char*)this)[24] + ((char*)this)[25] + ((char*)this)[26] + ((char*)this)[27] + ((char*)this)[28] + ((char*)this)[29] + ((char*)this)[30] + ((char*)this)[31];   // inline-cost knob (dead reads, DCE'd)
        ArrayClass2<CXMLSOMCursor>* live = (&doc->CursorStack);
        ArrayClass2<CXMLSOMCursor>* scratch = source;
        if (scratch != live) {
            scratch->CXMLSOMNode_resizeHashTable(0);
            if (live->Count != 0) {
                scratch->Assure(live->Count);   // 0x00592130
                if (scratch->Valid) {
                    int i = 0;
                    if (live->Count > 0) {
                        do {
                            scratch->GetElementRefIdx(i).operator=(live->GetElementRefIdx(i));   // 0x00592490 (2), 0x00592430
                            i++;
                        } while (i < live->Count);
                    }
                }
                scratch->Count = live->Count;
            }
        }
    }
    ~BlockC() {
        ArrayClass2<CXMLSOMCursor>* live = (&doc->CursorStack);
        ArrayClass2<CXMLSOMCursor>* src = source;
        if (live != src) {
            live->Assure(0);   // 0x00592130
            if (live->Pages != 0) live->Count = 0;
            if (src->Count != 0) {
                live->Assure(src->Count);   // 0x00592130
                if (live->Valid && src->Count > 0) {
                    ArrayClass2<CXMLSOMCursor>* s = src;
                    int i = 0;
                    do {
                        int jj = i;
                        CXMLSOMCursor* se = &s->Pages[i >> s->PageShift][s->PageMask & jj];
                        int dsh = live->PageShift;
                        int dmk = live->PageMask;
                        CXMLSOMCursor** dpg = live->Pages;
                        CXMLSOMCursor* de = &dpg[i >> dsh][dmk & i];
                        de->Node = se->Node;   // 0x0058b990's body (a call in the main, inline in the copy 0x005b2ef0)
                        de->ChildIdx = se->ChildIdx;
                        i++;
                    } while (i < src->Count);
                }
                live->Count = src->Count;
            }
        }
    }
};

bool CParamButton::ReadFromXMLSOM(CXMLSOMDocument& doc)   // 0x005bc040
{
    int dm = ((char*)this)[0] + ((char*)this)[1] + ((char*)this)[2] + ((char*)this)[3] + ((char*)this)[4] + ((char*)this)[5] + ((char*)this)[6] + ((char*)this)[7] + ((char*)this)[8] + ((char*)this)[9] + ((char*)this)[10] + ((char*)this)[11] + ((char*)this)[12] + ((char*)this)[13] + ((char*)this)[14] + ((char*)this)[15] + ((char*)this)[16] + ((char*)this)[17] + ((char*)this)[18] + ((char*)this)[19] + ((char*)this)[20] + ((char*)this)[21] + ((char*)this)[22] + ((char*)this)[23] + ((char*)this)[24] + ((char*)this)[25] + ((char*)this)[26] + ((char*)this)[27] + ((char*)this)[28] + ((char*)this)[29] + ((char*)this)[30] + ((char*)this)[31] + ((char*)this)[32] + ((char*)this)[33] + ((char*)this)[34] + ((char*)this)[35] + ((char*)this)[36] + ((char*)this)[37] + ((char*)this)[38] + ((char*)this)[39] + ((char*)this)[40] + ((char*)this)[41] + ((char*)this)[42] + ((char*)this)[43] + ((char*)this)[44] + ((char*)this)[45] + ((char*)this)[46] + ((char*)this)[47] + ((char*)this)[48] + ((char*)this)[49] + ((char*)this)[50] + ((char*)this)[51] + ((char*)this)[52] + ((char*)this)[53] + ((char*)this)[54] + ((char*)this)[55] + ((char*)this)[56] + ((char*)this)[57] + ((char*)this)[58] + ((char*)this)[59] + ((char*)this)[60] + ((char*)this)[61] + ((char*)this)[62] + ((char*)this)[63];   // inline-budget knob (dead reads, DCE'd)
    CParamControl::ReadFromXMLSOM(doc); // 0x005bad10
    doc.GetValue(CXStr("Style_Checkbox"), Style_Checkbox);   // 0x0058c990; 0x0062bf00
    doc.GetValue(CXStr("RadioGroup"), RadioGroup);   // 0x0058c700; 0x0062bef4
    doc.GetValue(CXStr("Text"), Text);   // 0x0058c700; 0x00613df4

    {
        BlockA a(&SavedCursors, &doc);
        if (doc.CursorPush()) {   // 0x0058bbd0
            do {
                // Left on purpose (measured, see the note above): the cursor and its node through int*
                int* cur = (int*)&doc.Cursor();   // 0x0058b510 (definer returns CXMLSOMCursor&)
                if (*cur == 0) {
                    void* p = CXMLSOMNode::operator new(0x50);   // 0x00591b00 (the definer, CXMLSOMNode::operator new)
                    int n = p ? (int)&((CXMLSOMNode*)p)->CXMLSOMNode::CXMLSOMNode() : 0;   // 0x0058b490 (the definer's CXMLSOMNode constructor, called explicitly)
                    *cur = n;
                    *(int*)(n + 0x4c) = 1;
                }
                cur = (int*)*cur;
                if (*cur == 0) {
                    // Left on purpose (measured, see the note above): the cursor and its node through int*
                    int* cur2 = (int*)&doc.Cursor();   // 0x0058b510 (definer returns CXMLSOMCursor&)
                    if (*cur2 == 0) {
                        void* p = CXMLSOMNode::operator new(0x50);   // 0x00591b00 (the definer, CXMLSOMNode::operator new)
                        int n = p ? (int)&((CXMLSOMNode*)p)->CXMLSOMNode::CXMLSOMNode() : 0;   // 0x0058b490 (the definer's CXMLSOMNode constructor, called explicitly)
                        *cur2 = n;
                        *(int*)(n + 0x4c) = 1;
                    }
                    int node = *cur2;
                    if (((CXStr*)(node + 4))->operator==((unsigned char*)"ButtonDrawTemplate")) {  // 0x0062ba38
                        ButtonDrawTemplate.ReadFromXMLSOM(doc);
                        break;
                    }
                }
            } while (doc.CursorNextSibling());   // 0x0058bdd0
        }
    }

    doc.GetValue(CXStr("SoundPressed"), SoundPressed);   // 0x0058c700; 0x0062bee4
    doc.GetValue(CXStr("SoundUp"), SoundUp);   // 0x0058c700; 0x0062bedc
    doc.GetValue(CXStr("SoundFlyby"), SoundFlyby);   // 0x0058c700; 0x0062bed0

    {
        BlockB b(&SavedCursors, &doc);
        if (doc.CursorPush()) {   // 0x0058bbd0
            do {
                // Left on purpose (measured, see the note above): the cursor and its node through int*
                int* cur = (int*)&doc.Cursor();   // 0x0058b510 (definer returns CXMLSOMCursor&)
                if (*cur == 0) {
                    void* p = CXMLSOMNode::operator new(0x50);   // 0x00591b00 (the definer, CXMLSOMNode::operator new)
                    int n = p ? (int)&((CXMLSOMNode*)p)->CXMLSOMNode::CXMLSOMNode() : 0;   // 0x0058b490 (the definer's CXMLSOMNode constructor, called explicitly)
                    *cur = n;
                    *(int*)(n + 0x4c) = 1;
                }
                int* sub = (int*)*cur;
                if (*sub == 0) {
                    // Left on purpose (measured, see the note above): the cursor and its node through int*
                    int* cur2 = (int*)&doc.Cursor();   // 0x0058b510 (definer returns CXMLSOMCursor&)
                    if (*cur2 == 0) {
                        void* p = CXMLSOMNode::operator new(0x50);   // 0x00591b00 (the definer, CXMLSOMNode::operator new)
                        int n = p ? (int)&((CXMLSOMNode*)p)->CXMLSOMNode::CXMLSOMNode() : 0;   // 0x0058b490 (the definer's CXMLSOMNode constructor, called explicitly)
                        *cur2 = n;
                        *(int*)(n + 0x4c) = 1;
                    }
                    int node = *cur2;
                    if (((CXStr*)(node + 4))->operator==((unsigned char*)"DecalOffset")) {   // 0x0062bec4
                        DecalOffset.ReadFromXMLSOM(doc);
                        break;
                    }
                }
            } while (doc.CursorNextSibling());   // 0x0058bdd0
        }
    }

    {
        BlockC c(&SavedCursors, &doc);
        if (doc.CursorPush()) {   // 0x0058bbd0
            do {
                // Left on purpose (measured, see the note above): the cursor and its node through int*
                int* cur = (int*)&doc.Cursor();   // 0x0058b510 (definer returns CXMLSOMCursor&)
                if (*cur == 0) {
                    void* p = CXMLSOMNode::operator new(0x50);   // 0x00591b00 (the definer, CXMLSOMNode::operator new)
                    int n = p ? (int)&((CXMLSOMNode*)p)->CXMLSOMNode::CXMLSOMNode() : 0;   // 0x0058b490 (the definer's CXMLSOMNode constructor, called explicitly)
                    *cur = n;
                    *(int*)(n + 0x4c) = 1;
                }
                int* sub = (int*)*cur;
                if (*sub == 0) {
                    // Left on purpose (measured, see the note above): the cursor and its node through int*
                    int* cur2 = (int*)&doc.Cursor();   // 0x0058b510 (definer returns CXMLSOMCursor&)
                    if (*cur2 == 0) {
                        void* p = CXMLSOMNode::operator new(0x50);   // 0x00591b00 (the definer, CXMLSOMNode::operator new)
                        int n = p ? (int)&((CXMLSOMNode*)p)->CXMLSOMNode::CXMLSOMNode() : 0;   // 0x0058b490 (the definer's CXMLSOMNode constructor, called explicitly)
                        *cur2 = n;
                        *(int*)(n + 0x4c) = 1;
                    }
                    int node = *cur2;
                    if (((CXStr*)(node + 4))->operator==((unsigned char*)"DecalSize")) {   // 0x0062beb8
                        DecalSize.ReadFromXMLSOM(doc);
                        break;
                    }
                }
            } while (doc.CursorNextSibling());   // 0x0058bdd0
        }
    }

    return true;
}
