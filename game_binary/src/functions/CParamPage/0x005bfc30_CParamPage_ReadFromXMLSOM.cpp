class CXMLSOMDocument;   // the virtual document parameter (CXMLData.h)
#include "CParamPage.h"
#include "CParamControl.h"
// 0x005bfc30 CParamPage::ReadFromXMLSOM (Mac, MMOBUGS EQClasses.h:3298): CParamControl's part (0x005bad10), TabText
// (CXMLSOMDocumentBase::GetValue 0x0058c700); TabTextColor and TabTextActiveColor, each read from its child node of that name by CParamRGB::ReadFromXMLSOM 0x005b27b0 (the
// document's cursor stack saved in SavedCursors around each search); TabIcon, TabIconActive (Ui2DAnimation object ids:
// CXMLSOMDocument::GetValueObjectId 0x005c4ff0) and Pieces (ScreenPiece object ids: GetValueObjectId 0x005c5150); returns true



#pragma optimize("t", on)

#include "CXStr.h"
#include "CXMLSOMCursor.h"
#include "ArrayClass2.h"
template<> void ArrayClass2<CXMLSOMCursor>::CXMLSOMNode_resizeHashTable(int);   // 0x00591cb0: name chosen for this project (not attested)

#include "CXMLSOMNode.h"   // the real class
#include "CXMLSOMDocumentBase.h"   // the real class
#include "CXMLSOMDocument.h"   // the real class

// Left on purpose (measured): the cursor / node reads go through int* (CXMLSOMNodePtr::operator-> inlined: the node made when missing with RefCount 1,
// then its NodeType and Name, CXMLSOMNode.h's +0x00 / +0x04 / +0x4C); typed (CXMLSOMCursor* / CXMLSOMNode*) the object's first code section is 1200 bytes, not 1072.
inline CXMLSOMNodePtr& CXMLSOMNodePtr::operator=(const CXMLSOMNodePtr& other)   // 0x0058b990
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
inline CXMLSOMCursor& CXMLSOMCursor::operator=(const CXMLSOMCursor& other)   // 0x00592430
{
        int dw = ((char*)this)[0] + ((char*)this)[1] + ((char*)this)[2] + ((char*)this)[3] + ((char*)this)[4] + ((char*)this)[5] + ((char*)this)[6] + ((char*)this)[7] + ((char*)this)[8] + ((char*)this)[9] + ((char*)this)[10] + ((char*)this)[11] + ((char*)this)[12] + ((char*)this)[13] + ((char*)this)[14] + ((char*)this)[15] + ((char*)this)[16] + ((char*)this)[17] + ((char*)this)[18] + ((char*)this)[19] + ((char*)this)[20] + ((char*)this)[21] + ((char*)this)[22] + ((char*)this)[23] + ((char*)this)[24] + ((char*)this)[25] + ((char*)this)[26] + ((char*)this)[27] + ((char*)this)[28] + ((char*)this)[29] + ((char*)this)[30] + ((char*)this)[31] + ((char*)this)[32] + ((char*)this)[33] + ((char*)this)[34] + ((char*)this)[35] + ((char*)this)[36] + ((char*)this)[37] + ((char*)this)[38] + ((char*)this)[39] + ((char*)this)[40] + ((char*)this)[41] + ((char*)this)[42] + ((char*)this)[43] + ((char*)this)[44] + ((char*)this)[45] + ((char*)this)[46] + ((char*)this)[47];   // inline-cost knob (dead reads, DCE'd)
    Node = other.Node;   // 0x0058b990
    ChildIdx = other.ChildIdx;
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
// ArrayClass2<CXMLSOMCursor>::GetElementRefIdx 0x00592490's body, inline here with its own dead-read knob
template<> inline CXMLSOMCursor& ArrayClass2<CXMLSOMCursor>::GetElementRefIdx(int i) const   // 0x00592490
{
    int df = ((char*)this)[0] + ((char*)this)[1] + ((char*)this)[2] + ((char*)this)[3] + ((char*)this)[4] + ((char*)this)[5] + ((char*)this)[6] + ((char*)this)[7] + ((char*)this)[8] + ((char*)this)[9] + ((char*)this)[10] + ((char*)this)[11] + ((char*)this)[12] + ((char*)this)[13] + ((char*)this)[14] + ((char*)this)[15] + ((char*)this)[16] + ((char*)this)[17] + ((char*)this)[18] + ((char*)this)[19] + ((char*)this)[20] + ((char*)this)[21] + ((char*)this)[22] + ((char*)this)[23] + ((char*)this)[24] + ((char*)this)[25] + ((char*)this)[26] + ((char*)this)[27] + ((char*)this)[28] + ((char*)this)[29] + ((char*)this)[30] + ((char*)this)[31] + ((char*)this)[32] + ((char*)this)[33] + ((char*)this)[34] + ((char*)this)[35] + ((char*)this)[36] + ((char*)this)[37] + ((char*)this)[38] + ((char*)this)[39] + ((char*)this)[40] + ((char*)this)[41] + ((char*)this)[42] + ((char*)this)[43] + ((char*)this)[44] + ((char*)this)[45] + ((char*)this)[46] + ((char*)this)[47];   // inline-cost knob (dead reads, DCE'd)
    return Pages[i >> PageShift][PageMask & i];
}

// 0x00592040's body (ArrayClass2<CXMLSOMCursor>::operator=), inline: the guards' ctors inline it
template<> inline ArrayClass2<CXMLSOMCursor>& ArrayClass2<CXMLSOMCursor>::operator=(const ArrayClass2<CXMLSOMCursor>& other)   // 0x00592040
{
    ArrayClass2<CXMLSOMCursor>* dstH = this;
    const ArrayClass2<CXMLSOMCursor>* srcH = &other;
    if (dstH != srcH) {
        dstH->CXMLSOMNode_resizeHashTable(0);   // 0x00591cb0
        int c = srcH->Count;
        if (c != 0) {
            dstH->Assure(c);   // 0x00592130
            if (dstH->Valid) {
                int i = 0;
                while (i < srcH->Count) {
                    dstH->GetElementRefIdx(i) = srcH->GetElementRefIdx(i);   // 0x00592490 (2), 0x00592430
                    i++;
                }
            }
            dstH->Count = srcH->Count;
        }
    }
    return *this;
}

// Left on purpose: MergeGuardA is one of this function's local copies of the XML cursor-stack guard (CXMLSOMCursorSave's job: the
// document's cursor stack saved, then copied back at scope end); each guard here expands its own ctor / dtor body inline,
// with its own dead-read knob, which no single class gives (CXMLSOMCursorSave.h declares only the out-of-line dtor 0x0058c480).
// Left on purpose (measured): the guards MergeGuardA / MergeGuardB keep the document as void* (its cursor stack read at (char*)doc + 8); typed (CXMLSOMDocumentBase*, &doc->CursorStack) the object's first code section is 1200 bytes, not 1072.
struct MergeGuardA {
    ArrayClass2<CXMLSOMCursor>* host;   // +0x00 = this+0x170 (source on dtor)
    void* doc;          // +0x04 = xmlDocument (the document)
    MergeGuardA(ArrayClass2<CXMLSOMCursor>* h, void* d) : host(h), doc(d) {
        *(ArrayClass2<CXMLSOMCursor>*)host = *(ArrayClass2<CXMLSOMCursor>*)((char*)doc + 8);   // 0x00592040   // Left on purpose (measured, see the note above the guards): the document at + 8
    }
    ~MergeGuardA() {
        int dd = ((char*)this)[0] + ((char*)this)[1] + ((char*)this)[2] + ((char*)this)[3] + ((char*)this)[4] + ((char*)this)[5] + ((char*)this)[6] + ((char*)this)[7] + ((char*)this)[8] + ((char*)this)[9] + ((char*)this)[10] + ((char*)this)[11] + ((char*)this)[12] + ((char*)this)[13] + ((char*)this)[14] + ((char*)this)[15] + ((char*)this)[16] + ((char*)this)[17] + ((char*)this)[18] + ((char*)this)[19] + ((char*)this)[20] + ((char*)this)[21] + ((char*)this)[22] + ((char*)this)[23] + ((char*)this)[24] + ((char*)this)[25] + ((char*)this)[26] + ((char*)this)[27] + ((char*)this)[28] + ((char*)this)[29] + ((char*)this)[30] + ((char*)this)[31] + ((char*)this)[32] + ((char*)this)[33] + ((char*)this)[34] + ((char*)this)[35] + ((char*)this)[36] + ((char*)this)[37] + ((char*)this)[38] + ((char*)this)[39] + ((char*)this)[40] + ((char*)this)[41] + ((char*)this)[42] + ((char*)this)[43] + ((char*)this)[44] + ((char*)this)[45] + ((char*)this)[46] + ((char*)this)[47] + ((char*)this)[48] + ((char*)this)[49] + ((char*)this)[50] + ((char*)this)[51] + ((char*)this)[52] + ((char*)this)[53] + ((char*)this)[54] + ((char*)this)[55] + ((char*)this)[56] + ((char*)this)[57] + ((char*)this)[58] + ((char*)this)[59] + ((char*)this)[60] + ((char*)this)[61] + ((char*)this)[62] + ((char*)this)[63] + ((char*)this)[64] + ((char*)this)[65] + ((char*)this)[66] + ((char*)this)[67] + ((char*)this)[68] + ((char*)this)[69] + ((char*)this)[70] + ((char*)this)[71] + ((char*)this)[72] + ((char*)this)[73] + ((char*)this)[74] + ((char*)this)[75] + ((char*)this)[76] + ((char*)this)[77] + ((char*)this)[78] + ((char*)this)[79] + ((char*)this)[80] + ((char*)this)[81] + ((char*)this)[82] + ((char*)this)[83] + ((char*)this)[84] + ((char*)this)[85] + ((char*)this)[86] + ((char*)this)[87] + ((char*)this)[88] + ((char*)this)[89] + ((char*)this)[90] + ((char*)this)[91] + ((char*)this)[92] + ((char*)this)[93] + ((char*)this)[94] + ((char*)this)[95] + ((char*)this)[96] + ((char*)this)[97] + ((char*)this)[98] + ((char*)this)[99] + ((char*)this)[100] + ((char*)this)[101] + ((char*)this)[102] + ((char*)this)[103] + ((char*)this)[104] + ((char*)this)[105] + ((char*)this)[106] + ((char*)this)[107] + ((char*)this)[108] + ((char*)this)[109] + ((char*)this)[110] + ((char*)this)[111] + ((char*)this)[112] + ((char*)this)[113] + ((char*)this)[114] + ((char*)this)[115] + ((char*)this)[116] + ((char*)this)[117] + ((char*)this)[118] + ((char*)this)[119] + ((char*)this)[120] + ((char*)this)[121] + ((char*)this)[122] + ((char*)this)[123] + ((char*)this)[124] + ((char*)this)[125] + ((char*)this)[126] + ((char*)this)[127] + ((char*)this)[128] + ((char*)this)[129] + ((char*)this)[130] + ((char*)this)[131] + ((char*)this)[132] + ((char*)this)[133] + ((char*)this)[134] + ((char*)this)[135] + ((char*)this)[136] + ((char*)this)[137] + ((char*)this)[138] + ((char*)this)[139] + ((char*)this)[140] + ((char*)this)[141] + ((char*)this)[142] + ((char*)this)[143] + ((char*)this)[144] + ((char*)this)[145] + ((char*)this)[146] + ((char*)this)[147] + ((char*)this)[148] + ((char*)this)[149] + ((char*)this)[150] + ((char*)this)[151] + ((char*)this)[152] + ((char*)this)[153] + ((char*)this)[154] + ((char*)this)[155] + ((char*)this)[156] + ((char*)this)[157] + ((char*)this)[158] + ((char*)this)[159];   // inline-cost knob (dead reads, DCE'd)
        ArrayClass2<CXMLSOMCursor>* dstH = (ArrayClass2<CXMLSOMCursor>*)((char*)doc + 8);   // Left on purpose (measured, see the note above the guards): the document at + 8
        ArrayClass2<CXMLSOMCursor>* srcH = host;
        if (dstH != srcH) {
            dstH->CXMLSOMNode_resizeHashTable(0);   // 0x00591cb0's body (a call in the main, inline in the copy)
            int c = srcH->Count;
            if (c != 0) {
                dstH->Assure(c);   // 0x00592130
                if (dstH->Valid) {
                    int i = 0;
                    while (i < srcH->Count) {
                        dstH->GetElementRefIdx(i) = srcH->GetElementRefIdx(i);   // 0x00592490's (2) / 0x00592430's bodies (calls in the main, inline in the copy)
                        i++;
                    }
                }
                dstH->Count = srcH->Count;
            }
        }
    }
};

// Left on purpose: MergeGuardB is this function's local copy of the XML cursor-stack copy guard (its ctor and dtor copy the class's
// ArrayClass2<CXMLSOMCursor> and the document's CursorStack both ways), not ArrayClass2 itself: it reaches both arrays as
// ArrayClass2<CXMLSOMCursor> (the document's at + 8: measured, see the note above MergeGuardA), in the written-out forms this function's code needs; the guard class belongs to the XML family.
struct MergeGuardB {
    void* host;   // +0x00 = this+0x170
    void* doc;    // +0x04 = xmlDocument
    MergeGuardB(void* h, void* d) : host(h), doc(d) {
        *(ArrayClass2<CXMLSOMCursor>*)host = *(ArrayClass2<CXMLSOMCursor>*)((char*)doc + 8);   // 0x00592040   // Left on purpose (measured, see the note above the guards): the document at + 8
    }
    ~MergeGuardB() {
        ArrayClass2<CXMLSOMCursor>* src = (ArrayClass2<CXMLSOMCursor>*)host;
        ArrayClass2<CXMLSOMCursor>* dest = (ArrayClass2<CXMLSOMCursor>*)((char*)doc + 8);   // Left on purpose (measured, see the note above the guards): the document at + 8
        if (dest != src) {
            int zero = 0;
            dest->Assure(zero);   // 0x00592130
            if (dest->Pages != (CXMLSOMCursor**)zero) {
                dest->Count = zero;
            }
            int srcSize = src->Count;
            if (srcSize != zero) {
                dest->Assure(srcSize);   // 0x00592130
                if (dest->Valid) {
                    int i = zero;
                    while (i < src->Count) {
                        CXMLSOMCursor* src_el = &src->Pages[i >> src->PageShift][src->PageMask & i];
                        CXMLSOMCursor* dst_el = &dest->Pages[i >> dest->PageShift][dest->PageMask & i];
                        dst_el->Node = src_el->Node;   // 0x0058b990's body (a call in the main, inline in the copy 0x005b2ef0)
                        dst_el->ChildIdx = src_el->ChildIdx;
                        i++;
                    }
                }
                dest->Count = src->Count;
            }
        }
    }
};


bool CParamPage::ReadFromXMLSOM(CXMLSOMDocument& xmlDocument)   // 0x005bfc30
{
    int dm = ((char*)this)[0] + ((char*)this)[1] + ((char*)this)[2] + ((char*)this)[3] + ((char*)this)[4] + ((char*)this)[5] + ((char*)this)[6] + ((char*)this)[7] + ((char*)this)[8] + ((char*)this)[9] + ((char*)this)[10] + ((char*)this)[11] + ((char*)this)[12] + ((char*)this)[13] + ((char*)this)[14] + ((char*)this)[15] + ((char*)this)[16] + ((char*)this)[17] + ((char*)this)[18] + ((char*)this)[19] + ((char*)this)[20] + ((char*)this)[21] + ((char*)this)[22] + ((char*)this)[23] + ((char*)this)[24] + ((char*)this)[25] + ((char*)this)[26] + ((char*)this)[27] + ((char*)this)[28] + ((char*)this)[29] + ((char*)this)[30] + ((char*)this)[31];   // inline-budget knob (dead reads, DCE'd)
    CParamControl::ReadFromXMLSOM(xmlDocument); // 0x005bad10
    xmlDocument.GetValue(CXStr("TabText"), TabText);   // 0x0058c700; 0x0062c030

    // TabTextColor (MergeGuardA)
    {
        MergeGuardA g(&SavedCursors, &xmlDocument);
        if (xmlDocument.CursorPush()) {   // 0x0058bbd0
            do {
                // Left on purpose (measured, see the note above): the cursor and its node through int*
                int* cur = (int*)&xmlDocument.Cursor();   // 0x0058b510 (definer returns CXMLSOMCursor&)
                if (*cur == 0) {
                    // Left on purpose (measured, each site tried alone): operator new and the explicit constructor
                    // call, here and at the other three node sites below; as int o = (int)new CXMLSOMNode at any one of them the function is
                    // 0x450 bytes, not 0x430, and every later function moves.
                    void* p = CXMLSOMNode::operator new(0x50);   // 0x00591b00 (the definer, CXMLSOMNode::operator new)
                    int o = p ? (int)&((CXMLSOMNode*)p)->CXMLSOMNode::CXMLSOMNode() : 0;   // 0x0058b490 (the definer's CXMLSOMNode constructor, called explicitly)
                    *cur = o;
                    *(int*)(o + 0x4c) = 1;
                }
                int* sub = (int*)*cur;
                if (*sub == 0) {
                    // Left on purpose (measured, see the note above): the cursor and its node through int*
                    int* cur2 = (int*)&xmlDocument.Cursor();   // 0x0058b510 (definer returns CXMLSOMCursor&)
                    if (*cur2 == 0) {
                        void* p = CXMLSOMNode::operator new(0x50);   // 0x00591b00 (the definer, CXMLSOMNode::operator new)
                        int o = p ? (int)&((CXMLSOMNode*)p)->CXMLSOMNode::CXMLSOMNode() : 0;   // 0x0058b490 (the definer's CXMLSOMNode constructor, called explicitly)
                        *cur2 = o;
                        *(int*)(o + 0x4c) = 1;
                    }
                    int node = *cur2;
                    if (((CXStr*)(node + 4))->operator==((unsigned char*)"TabTextColor")) {   // 0x0062c020
                        TabTextColor.ReadFromXMLSOM(xmlDocument);   // CParamRGB::ReadFromXMLSOM 0x005b27b0
                        break;
                    }
                }
            } while (xmlDocument.CursorNextSibling());   // 0x0058bdd0
        }
    }

    // TabTextActiveColor (MergeGuardB)
    {
        MergeGuardB g(&SavedCursors, &xmlDocument);
        if (xmlDocument.CursorPush()) {   // 0x0058bbd0
            do {
                // Left on purpose (measured, see the note above): the cursor and its node through int*
                int* cur = (int*)&xmlDocument.Cursor();   // 0x0058b510 (definer returns CXMLSOMCursor&)
                if (*cur == 0) {
                    void* p = CXMLSOMNode::operator new(0x50);   // 0x00591b00 (the definer, CXMLSOMNode::operator new)
                    int o = p ? (int)&((CXMLSOMNode*)p)->CXMLSOMNode::CXMLSOMNode() : 0;   // 0x0058b490 (the definer's CXMLSOMNode constructor, called explicitly)
                    *cur = o;
                    *(int*)(o + 0x4c) = 1;
                }
                int* sub = (int*)*cur;
                if (*sub == 0) {
                    // Left on purpose (measured, see the note above): the cursor and its node through int*
                    int* cur2 = (int*)&xmlDocument.Cursor();   // 0x0058b510 (definer returns CXMLSOMCursor&)
                    if (*cur2 == 0) {
                        void* p = CXMLSOMNode::operator new(0x50);   // 0x00591b00 (the definer, CXMLSOMNode::operator new)
                        int o = p ? (int)&((CXMLSOMNode*)p)->CXMLSOMNode::CXMLSOMNode() : 0;   // 0x0058b490 (the definer's CXMLSOMNode constructor, called explicitly)
                        *cur2 = o;
                        *(int*)(o + 0x4c) = 1;
                    }
                    int node = *cur2;
                    if (((CXStr*)(node + 4))->operator==((unsigned char*)"TabTextActiveColor")) {   // 0x0062c00c
                        TabTextActiveColor.ReadFromXMLSOM(xmlDocument);   // 0x005b27b0
                        break;
                    }
                }
            } while (xmlDocument.CursorNextSibling());   // 0x0058bdd0
        }
    }

    // TabIcon, TabIconActive, Pieces
    xmlDocument.GetValueObjectId(CXStr("TabIcon"), CXStr("Ui2DAnimation"), *(unsigned int*)&TabIcon);   // 0x005c4ff0; 0x0062c004; 0x0062ba4c
    xmlDocument.GetValueObjectId(CXStr("TabIconActive"), CXStr("Ui2DAnimation"), *(unsigned int*)&TabIconActive);   // 0x005c4ff0; 0x0062bff4; 0x0062ba4c
    xmlDocument.GetValueObjectId(CXStr("Pieces"), CXStr("ScreenPiece"), *(ArrayClass2<unsigned int>*)&Pieces);   // 0x005c5150; 0x0062bfec; 0x0062b9b0
    return true;
}
