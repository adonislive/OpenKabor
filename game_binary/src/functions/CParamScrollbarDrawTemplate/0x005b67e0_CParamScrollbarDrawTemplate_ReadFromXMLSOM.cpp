class CXMLSOMDocument;   // the virtual document parameter (CXMLData.h)
#include "CParamScrollbarDrawTemplate.h"
#include "CParamClass.h"
// 0x005b67e0 CParamScrollbarDrawTemplate::ReadFromXMLSOM (Mac, MMOBUGS EQClasses.h:3377): CParamClass's part (0x005b2620); then UpButton,
// DownButton and Thumb, each read from its child node of that name (the document's cursor stack saved in SavedCursors around each
// search), MiddleTextureInfo (CXMLSOMDocumentBase::GetValue 0x0058c700), then MiddleTint from its child; returns true

#pragma optimize("t", on)



#include "CXStr.h"
template<> void ArrayClass2<CXMLSOMCursor>::CXMLSOMNode_resizeHashTable(int);   // 0x00591cb0: name chosen for this project (not attested)

#include "CXMLSOMNode.h"   // the real class
#include "CXMLSOMDocumentBase.h"   // the real class



// Left on purpose: HashEntry is this file's form of CXMLSOMCursor (the node pointer + the index) for its own local declarations (see the file's notes),
// with the assignment bodies (and their dead-read knobs) this function's code expands inline.
struct HashEntry {   // the 8-byte element (CXMLSOMCursor: the node pointer + the index)
    CXMLSOMNode* Node;
    int ChildIdx;
    HashEntry& CursorAssign(const HashEntry& other)   // 0x00592430's body (CXMLSOMCursor::operator=): the node assign + the index
    {
        *this = other;   // 0x0058b990
        ChildIdx = other.ChildIdx;
        return *this;
    }
    HashEntry& operator=(const HashEntry& other);   // 0x0058b990's body (CXMLSOMNodePtr::operator=), inline below
    // the same assign behind an inline-cost knob (GuardMergeB's): a call in the main's inlined ~GuardMergeB, inline in its
    // out-of-line copy (0x005b2ef0)
    HashEntry& NodeAssign(const HashEntry& other)   // 0x0058b990
    {
        int dk = ((char*)this)[0] + ((char*)this)[1] + ((char*)this)[2] + ((char*)this)[3] + ((char*)this)[4] + ((char*)this)[5] + ((char*)this)[6] + ((char*)this)[7] + ((char*)this)[8] + ((char*)this)[9] + ((char*)this)[10] + ((char*)this)[11] + ((char*)this)[12] + ((char*)this)[13] + ((char*)this)[14] + ((char*)this)[15] + ((char*)this)[16] + ((char*)this)[17] + ((char*)this)[18] + ((char*)this)[19] + ((char*)this)[20] + ((char*)this)[21] + ((char*)this)[22] + ((char*)this)[23];   // inline-cost knob (dead reads, DCE'd)
        return *this = other;   // 0x0058b990
    }
};
inline HashEntry& HashEntry::operator=(const HashEntry& other)   // 0x0058b990's body
{
    HashEntry* source = (HashEntry*)&other;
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

// GuardMergeA's cursor assign: CXMLSOMCursor::operator= 0x00592430 under its real name,
// inline here with the view's knob (a call in the main's inlined ~GuardMergeA, inline in its copy); this file's out-of-line
// copy is ??4CXMLSOMCursor@@QAEAAV0@ABV0@@Z (pick-any)
inline CXMLSOMCursor& CXMLSOMCursor::operator=(const CXMLSOMCursor& other)   // 0x00592430
{
    int dw = ((char*)this)[0] + ((char*)this)[1] + ((char*)this)[2] + ((char*)this)[3] + ((char*)this)[4] + ((char*)this)[5] + ((char*)this)[6] + ((char*)this)[7] + ((char*)this)[8] + ((char*)this)[9] + ((char*)this)[10] + ((char*)this)[11] + ((char*)this)[12] + ((char*)this)[13] + ((char*)this)[14] + ((char*)this)[15] + ((char*)this)[16] + ((char*)this)[17] + ((char*)this)[18] + ((char*)this)[19] + ((char*)this)[20] + ((char*)this)[21] + ((char*)this)[22] + ((char*)this)[23] + ((char*)this)[24] + ((char*)this)[25] + ((char*)this)[26] + ((char*)this)[27] + ((char*)this)[28] + ((char*)this)[29] + ((char*)this)[30] + ((char*)this)[31] + ((char*)this)[32] + ((char*)this)[33] + ((char*)this)[34] + ((char*)this)[35] + ((char*)this)[36] + ((char*)this)[37] + ((char*)this)[38] + ((char*)this)[39] + ((char*)this)[40] + ((char*)this)[41] + ((char*)this)[42] + ((char*)this)[43] + ((char*)this)[44] + ((char*)this)[45] + ((char*)this)[46] + ((char*)this)[47];   // inline-cost knob (dead reads, DCE'd), as the view had it
    ((HashEntry*)this)->CursorAssign(*(const HashEntry*)&other);   // 0x00592430; the node assign + the index
    return *this;
}

// 0x00591cb0: name chosen for this project (not attested)
template<> inline void ArrayClass2<CXMLSOMCursor>::CXMLSOMNode_resizeHashTable(int n)   // 0x00591cb0
{
    int dk = ((char*)this)[0] + ((char*)this)[1] + ((char*)this)[2] + ((char*)this)[3] + ((char*)this)[4] + ((char*)this)[5] + ((char*)this)[6] + ((char*)this)[7] + ((char*)this)[8] + ((char*)this)[9] + ((char*)this)[10] + ((char*)this)[11] + ((char*)this)[12] + ((char*)this)[13] + ((char*)this)[14] + ((char*)this)[15] + ((char*)this)[16] + ((char*)this)[17] + ((char*)this)[18] + ((char*)this)[19] + ((char*)this)[20] + ((char*)this)[21] + ((char*)this)[22] + ((char*)this)[23] + ((char*)this)[24] + ((char*)this)[25] + ((char*)this)[26] + ((char*)this)[27] + ((char*)this)[28] + ((char*)this)[29] + ((char*)this)[30] + ((char*)this)[31] + ((char*)this)[32] + ((char*)this)[33] + ((char*)this)[34] + ((char*)this)[35] + ((char*)this)[36] + ((char*)this)[37] + ((char*)this)[38] + ((char*)this)[39] + ((char*)this)[40] + ((char*)this)[41] + ((char*)this)[42] + ((char*)this)[43] + ((char*)this)[44] + ((char*)this)[45] + ((char*)this)[46] + ((char*)this)[47];   // inline-cost knob (dead reads, DCE'd)
    ((ArrayClass2<CXMLSOMCursor>*)this)->Assure(n);   // 0x00592130
    if (((ArrayClass2<CXMLSOMCursor>*)this)->Pages != 0) {
        ((ArrayClass2<CXMLSOMCursor>*)this)->Count = n;
    }
}
// ArrayClass2<CXMLSOMCursor>::GetElementRefIdx 0x00592490 under its real name, the view's body and knob as a file-local specialization (direct casts,
// no local: a local raises the inline cost), so this file's out-of-line copy is 0x00592490's ?GetElementRefIdx@?$ArrayClass2@VCXMLSOMCursor@@@@QBEAAVCXMLSOMCursor@@H@Z
template<> inline CXMLSOMCursor& ArrayClass2<CXMLSOMCursor>::GetElementRefIdx(int i) const   // 0x00592490
{
    int df = ((char*)this)[0] + ((char*)this)[1] + ((char*)this)[2] + ((char*)this)[3] + ((char*)this)[4] + ((char*)this)[5] + ((char*)this)[6] + ((char*)this)[7] + ((char*)this)[8] + ((char*)this)[9] + ((char*)this)[10] + ((char*)this)[11] + ((char*)this)[12] + ((char*)this)[13] + ((char*)this)[14] + ((char*)this)[15] + ((char*)this)[16] + ((char*)this)[17] + ((char*)this)[18] + ((char*)this)[19] + ((char*)this)[20] + ((char*)this)[21] + ((char*)this)[22] + ((char*)this)[23] + ((char*)this)[24] + ((char*)this)[25] + ((char*)this)[26] + ((char*)this)[27] + ((char*)this)[28] + ((char*)this)[29] + ((char*)this)[30] + ((char*)this)[31] + ((char*)this)[32] + ((char*)this)[33] + ((char*)this)[34] + ((char*)this)[35] + ((char*)this)[36] + ((char*)this)[37] + ((char*)this)[38] + ((char*)this)[39] + ((char*)this)[40] + ((char*)this)[41] + ((char*)this)[42] + ((char*)this)[43] + ((char*)this)[44] + ((char*)this)[45] + ((char*)this)[46] + ((char*)this)[47];   // inline-cost knob (dead reads, DCE'd)
    return Pages[i >> PageShift][PageMask & i];
}
// ~GuardCopy = ArrayClass2<CXMLSOMCursor>::operator= -> HashEntry::CursorAssign -> HashEntry::operator=, all inline: its out-of-line copy
// inlines all three (the binary's 0x005b2ef0); the knob below makes the main's two GuardCopy dtor sites call the array
// assign out of line (0x00592040), as the original's. (GuardMergeA / GuardMergeB keep their hand forms.)
template<> inline ArrayClass2<CXMLSOMCursor>& ArrayClass2<CXMLSOMCursor>::operator=(const ArrayClass2<CXMLSOMCursor>& other)   // 0x00592040's body (file-local, under its real name; its copy folds onto 0x00592040)
{
    int dk = ((char*)this)[0] + ((char*)this)[1] + ((char*)this)[2] + ((char*)this)[3] + ((char*)this)[4] + ((char*)this)[5] + ((char*)this)[6] + ((char*)this)[7] + ((char*)this)[8] + ((char*)this)[9] + ((char*)this)[10] + ((char*)this)[11] + ((char*)this)[12] + ((char*)this)[13] + ((char*)this)[14] + ((char*)this)[15] + ((char*)this)[16] + ((char*)this)[17] + ((char*)this)[18] + ((char*)this)[19] + ((char*)this)[20] + ((char*)this)[21] + ((char*)this)[22] + ((char*)this)[23] + ((char*)this)[24] + ((char*)this)[25] + ((char*)this)[26] + ((char*)this)[27] + ((char*)this)[28] + ((char*)this)[29] + ((char*)this)[30] + ((char*)this)[31] + ((char*)this)[32] + ((char*)this)[33] + ((char*)this)[34] + ((char*)this)[35] + ((char*)this)[36] + ((char*)this)[37] + ((char*)this)[38] + ((char*)this)[39] + ((char*)this)[40] + ((char*)this)[41] + ((char*)this)[42] + ((char*)this)[43] + ((char*)this)[44] + ((char*)this)[45] + ((char*)this)[46] + ((char*)this)[47];   // inline-cost knob (dead reads, DCE'd)
    ArrayClass2<CXMLSOMCursor>* d2 = this;
    ArrayClass2<CXMLSOMCursor>* s2 = (ArrayClass2<CXMLSOMCursor>*)&other;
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
                        HashEntry* se = (HashEntry*)&s2->Pages[i >> s2->PageShift][s2->PageMask & i];
                        HashEntry* de = (HashEntry*)&d2->Pages[i >> d2->PageShift][d2->PageMask & i];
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

// UpButton / DownButton: the array assign (0x00592040) both ways, in the ctor and in the dtor
// Left on purpose: GuardCopy is one of this function's local copies of the XML cursor-stack guard (CXMLSOMCursorSave's job: the
// document's cursor stack saved, then copied back at scope end); each guard here expands its own ctor / dtor body inline,
// with its own dead-read knob, which no single class gives (CXMLSOMCursorSave.h declares only the out-of-line dtor 0x0058c480).
struct GuardCopy {
    ArrayClass2<CXMLSOMCursor>* source;   // +0  &this->SavedCursors
    CXMLSOMDocumentBase* doc;        // +4  the document
    GuardCopy(ArrayClass2<CXMLSOMCursor>* s, CXMLSOMDocumentBase* d) : source(s), doc(d) { ((ArrayClass2<CXMLSOMCursor>*)(source))->operator=(*(&doc->CursorStack)); }   // 0x00592040
    ~GuardCopy()
    {
        *(&doc->CursorStack) = *source;   // 0x00592040's body (ArrayClass2<CXMLSOMCursor>::operator=; out of line in the main, inline in the copy 0x005b2ef0)
    }
};

// Thumb: the dtor's copy back written out (ArrayClass2<CXMLSOMCursor>::GetElementRefIdx 0x00592490, CXMLSOMCursor::operator= 0x00592430)
// Left on purpose: GuardMergeA is one of this function's local copies of the XML cursor-stack guard (CXMLSOMCursorSave's job: the
// document's cursor stack saved, then copied back at scope end); each guard here expands its own ctor / dtor body inline,
// with its own dead-read knob, which no single class gives (CXMLSOMCursorSave.h declares only the out-of-line dtor 0x0058c480).
struct GuardMergeA {
    ArrayClass2<CXMLSOMCursor>* source;   // +0
    CXMLSOMDocumentBase* doc;        // +4
    GuardMergeA(ArrayClass2<CXMLSOMCursor>* s, CXMLSOMDocumentBase* d) : source(s), doc(d) { ((ArrayClass2<CXMLSOMCursor>*)(source))->operator=(*(&doc->CursorStack)); }   // 0x00592040
    ~GuardMergeA() {
        int dd = ((char*)this)[0] + ((char*)this)[1] + ((char*)this)[2] + ((char*)this)[3] + ((char*)this)[4] + ((char*)this)[5] + ((char*)this)[6] + ((char*)this)[7] + ((char*)this)[8] + ((char*)this)[9] + ((char*)this)[10] + ((char*)this)[11] + ((char*)this)[12] + ((char*)this)[13] + ((char*)this)[14] + ((char*)this)[15] + ((char*)this)[16] + ((char*)this)[17] + ((char*)this)[18] + ((char*)this)[19] + ((char*)this)[20] + ((char*)this)[21] + ((char*)this)[22] + ((char*)this)[23] + ((char*)this)[24] + ((char*)this)[25] + ((char*)this)[26] + ((char*)this)[27] + ((char*)this)[28] + ((char*)this)[29] + ((char*)this)[30] + ((char*)this)[31] + ((char*)this)[32] + ((char*)this)[33] + ((char*)this)[34] + ((char*)this)[35] + ((char*)this)[36] + ((char*)this)[37] + ((char*)this)[38] + ((char*)this)[39] + ((char*)this)[40] + ((char*)this)[41] + ((char*)this)[42] + ((char*)this)[43] + ((char*)this)[44] + ((char*)this)[45] + ((char*)this)[46] + ((char*)this)[47] + ((char*)this)[48] + ((char*)this)[49] + ((char*)this)[50] + ((char*)this)[51] + ((char*)this)[52] + ((char*)this)[53] + ((char*)this)[54] + ((char*)this)[55] + ((char*)this)[56] + ((char*)this)[57] + ((char*)this)[58] + ((char*)this)[59] + ((char*)this)[60] + ((char*)this)[61] + ((char*)this)[62] + ((char*)this)[63] + ((char*)this)[64] + ((char*)this)[65] + ((char*)this)[66] + ((char*)this)[67] + ((char*)this)[68] + ((char*)this)[69] + ((char*)this)[70] + ((char*)this)[71] + ((char*)this)[72] + ((char*)this)[73] + ((char*)this)[74] + ((char*)this)[75] + ((char*)this)[76] + ((char*)this)[77] + ((char*)this)[78] + ((char*)this)[79] + ((char*)this)[80] + ((char*)this)[81] + ((char*)this)[82] + ((char*)this)[83] + ((char*)this)[84] + ((char*)this)[85] + ((char*)this)[86] + ((char*)this)[87] + ((char*)this)[88] + ((char*)this)[89] + ((char*)this)[90] + ((char*)this)[91] + ((char*)this)[92] + ((char*)this)[93] + ((char*)this)[94] + ((char*)this)[95] + ((char*)this)[96] + ((char*)this)[97] + ((char*)this)[98] + ((char*)this)[99] + ((char*)this)[100] + ((char*)this)[101] + ((char*)this)[102] + ((char*)this)[103] + ((char*)this)[104] + ((char*)this)[105] + ((char*)this)[106] + ((char*)this)[107] + ((char*)this)[108] + ((char*)this)[109] + ((char*)this)[110] + ((char*)this)[111] + ((char*)this)[112] + ((char*)this)[113] + ((char*)this)[114] + ((char*)this)[115] + ((char*)this)[116] + ((char*)this)[117] + ((char*)this)[118] + ((char*)this)[119] + ((char*)this)[120] + ((char*)this)[121] + ((char*)this)[122] + ((char*)this)[123] + ((char*)this)[124] + ((char*)this)[125] + ((char*)this)[126] + ((char*)this)[127] + ((char*)this)[128] + ((char*)this)[129] + ((char*)this)[130] + ((char*)this)[131] + ((char*)this)[132] + ((char*)this)[133] + ((char*)this)[134] + ((char*)this)[135] + ((char*)this)[136] + ((char*)this)[137] + ((char*)this)[138] + ((char*)this)[139] + ((char*)this)[140] + ((char*)this)[141] + ((char*)this)[142] + ((char*)this)[143] + ((char*)this)[144] + ((char*)this)[145] + ((char*)this)[146] + ((char*)this)[147] + ((char*)this)[148] + ((char*)this)[149] + ((char*)this)[150] + ((char*)this)[151] + ((char*)this)[152] + ((char*)this)[153] + ((char*)this)[154] + ((char*)this)[155] + ((char*)this)[156] + ((char*)this)[157] + ((char*)this)[158] + ((char*)this)[159];   // inline-cost knob (dead reads, DCE'd)
        ArrayClass2<CXMLSOMCursor>* dst = (&doc->CursorStack);
        ArrayClass2<CXMLSOMCursor>* src = source;
        if (dst != src) {
            ((ArrayClass2<CXMLSOMCursor>*)(dst))->CXMLSOMNode_resizeHashTable(0);   // 0x00591cb0's body (a call in the main, inline in the copy)
            int c = src->Count;
            if (c != 0) {
                ((ArrayClass2<CXMLSOMCursor>*)(dst))->Assure(c);   // 0x00592130
                if (dst->Valid) {
                    int i = 0;
                    while (i < src->Count) {
                        ((ArrayClass2<CXMLSOMCursor>*)dst)->GetElementRefIdx(i) = ((ArrayClass2<CXMLSOMCursor>*)src)->GetElementRefIdx(i);   // 0x00592490's (2) / 0x00592430's bodies (calls in the main, inline in the copy)
                        i++;
                    }
                }
                dst->Count = src->Count;
            }
        }
    }
};

// MiddleTint: the dtor's copy back written out on the pages (CXMLSOMNodePtr::operator= 0x0058b990)
// Left on purpose: GuardMergeB is this function's local copy of the XML cursor-stack copy guard (its ctor and dtor copy the class's
// ArrayClass2<CXMLSOMCursor> and the document's +8 one both ways), not a view of ArrayClass2: it reaches the arrays through the
// labelled view ArrayClass2<CXMLSOMCursor>, in the written-out forms this function's code needs; the guard class belongs to the XML family.
struct GuardMergeB {
    ArrayClass2<CXMLSOMCursor>* source;   // +0
    CXMLSOMDocumentBase* doc;        // +4
    GuardMergeB(ArrayClass2<CXMLSOMCursor>* s, CXMLSOMDocumentBase* d) : source(s), doc(d) { int dc = 0; ((ArrayClass2<CXMLSOMCursor>*)(source))->operator=(*(&doc->CursorStack)); }   // 0x00592040
    ~GuardMergeB() {
        ArrayClass2<CXMLSOMCursor>* src = source;
        ArrayClass2<CXMLSOMCursor>* dest = (&doc->CursorStack);
        if (dest != src) {
            int zero = 0;
            ((ArrayClass2<CXMLSOMCursor>*)(dest))->Assure(zero);   // 0x00592130
            if (dest->Pages != (CXMLSOMCursor**)zero) {
                dest->Count = zero;
            }
            int srcSize = src->Count;
            if (srcSize != zero) {
                ((ArrayClass2<CXMLSOMCursor>*)(dest))->Assure(srcSize);   // 0x00592130
                if (dest->Valid) {
                    int i = zero;
                    while (i < src->Count) {
                        CXMLSOMCursor* sb = src->Pages[i >> src->PageShift];
                        HashEntry* src_el = (HashEntry*)&sb[src->PageMask & i];
                        int dmask = dest->PageMask;
                        HashEntry* dst_el = (HashEntry*)&dest->Pages[i >> dest->PageShift][dmask & i];
                        dst_el->NodeAssign(*src_el);   // 0x0058b990's body (a call in the main, inline in the copy 0x005b2ef0)
                        dst_el->ChildIdx = src_el->ChildIdx;
                        i++;
                    }
                }
                dest->Count = src->Count;
            }
        }
    }
};




bool CParamScrollbarDrawTemplate::ReadFromXMLSOM(CXMLSOMDocument& xmlDocument)   // 0x005b67e0
{
    CParamClass::ReadFromXMLSOM(xmlDocument); // 0x005b2620
    ArrayClass2<CXMLSOMCursor>* src = &((CXMLSOMDocumentBase*)&xmlDocument)->CursorStack;

    // UpButton (its first node check through CXMLSOMNodePtr::Assure 0x0058b250)
    {
        GuardCopy guard(&SavedCursors, (CXMLSOMDocumentBase*)&xmlDocument);
        if (((CXMLSOMDocumentBase*)&xmlDocument)->CursorPush()) {   // 0x0058bbd0
            do {
                CXMLSOMCursor* cur = &((CXMLSOMDocumentBase*)&xmlDocument)->Cursor();   // 0x0058b510 (definer returns CXMLSOMCursor&)
                cur->Node.Assure();   // 0x0058b250
                CXMLSOMNode* n = cur->Node.Node;
                if (n->NodeType == 0) {
                    cur = &((CXMLSOMDocumentBase*)&xmlDocument)->Cursor();   // 0x0058b510 (definer returns CXMLSOMCursor&)
                    if (cur->Node.Node == 0) {
                        void* p = CXMLSOMNode::operator new(0x50);   // 0x00591b00 (the definer, CXMLSOMNode::operator new)
                        CXMLSOMNode* o = p ? &((CXMLSOMNode*)p)->CXMLSOMNode::CXMLSOMNode() : 0;   // 0x0058b490 (the definer's CXMLSOMNode constructor, called explicitly)
                        cur->Node.Node = o;
                        o->RefCount = 1;
                    }
                    n = cur->Node.Node;
                    if (n->Name.operator==((unsigned char*)("UpButton"))) {   // 0x005fced0
                        UpButton.ReadFromXMLSOM(xmlDocument);
                        break;
                    }
                }
            } while (((CXMLSOMDocumentBase*)&xmlDocument)->CursorNextSibling());   // 0x0058bdd0
        }
    }

    // DownButton (the node checks written out)
    {
        GuardCopy guard(&SavedCursors, (CXMLSOMDocumentBase*)&xmlDocument);
        if (((CXMLSOMDocumentBase*)&xmlDocument)->CursorPush()) {   // 0x0058bbd0
            do {
                CXMLSOMCursor* cur = &((CXMLSOMDocumentBase*)&xmlDocument)->Cursor();   // 0x0058b510 (definer returns CXMLSOMCursor&)
                if (cur->Node.Node == 0) {
                    void* p = CXMLSOMNode::operator new(0x50);   // 0x00591b00 (the definer, CXMLSOMNode::operator new)
                    CXMLSOMNode* o = p ? &((CXMLSOMNode*)p)->CXMLSOMNode::CXMLSOMNode() : 0;   // 0x0058b490 (the definer's CXMLSOMNode constructor, called explicitly)
                    cur->Node.Node = o;
                    o->RefCount = 1;
                }
                CXMLSOMNode* n = cur->Node.Node;
                if (n->NodeType == 0) {
                    cur = &((CXMLSOMDocumentBase*)&xmlDocument)->Cursor();   // 0x0058b510 (definer returns CXMLSOMCursor&)
                    if (cur->Node.Node == 0) {
                        void* p = CXMLSOMNode::operator new(0x50);   // 0x00591b00 (the definer, CXMLSOMNode::operator new)
                        CXMLSOMNode* o = p ? &((CXMLSOMNode*)p)->CXMLSOMNode::CXMLSOMNode() : 0;   // 0x0058b490 (the definer's CXMLSOMNode constructor, called explicitly)
                        cur->Node.Node = o;
                        o->RefCount = 1;
                    }
                    n = cur->Node.Node;
                    if (n->Name.operator==((unsigned char*)("DownButton"))) {   // 0x0062bc9c
                        DownButton.ReadFromXMLSOM(xmlDocument);
                        break;
                    }
                }
            } while (((CXMLSOMDocumentBase*)&xmlDocument)->CursorNextSibling());   // 0x0058bdd0
        }
    }

    // Thumb (GuardMergeA)
    {
        GuardMergeA guard(&SavedCursors, (CXMLSOMDocumentBase*)&xmlDocument);
        if (((CXMLSOMDocumentBase*)&xmlDocument)->CursorPush()) {   // 0x0058bbd0
            do {
                CXMLSOMCursor* cur = &((CXMLSOMDocumentBase*)&xmlDocument)->Cursor();   // 0x0058b510 (definer returns CXMLSOMCursor&)
                if (cur->Node.Node == 0) {
                    void* p = CXMLSOMNode::operator new(0x50);   // 0x00591b00 (the definer, CXMLSOMNode::operator new)
                    CXMLSOMNode* o = p ? &((CXMLSOMNode*)p)->CXMLSOMNode::CXMLSOMNode() : 0;   // 0x0058b490 (the definer's CXMLSOMNode constructor, called explicitly)
                    cur->Node.Node = o;
                    o->RefCount = 1;
                }
                CXMLSOMNode* n = cur->Node.Node;
                if (n->NodeType == 0) {
                    cur = &((CXMLSOMDocumentBase*)&xmlDocument)->Cursor();   // 0x0058b510 (definer returns CXMLSOMCursor&)
                    if (cur->Node.Node == 0) {
                        void* p = CXMLSOMNode::operator new(0x50);   // 0x00591b00 (the definer, CXMLSOMNode::operator new)
                        CXMLSOMNode* o = p ? &((CXMLSOMNode*)p)->CXMLSOMNode::CXMLSOMNode() : 0;   // 0x0058b490 (the definer's CXMLSOMNode constructor, called explicitly)
                        cur->Node.Node = o;
                        o->RefCount = 1;
                    }
                    n = cur->Node.Node;
                    if (n->Name.operator==((unsigned char*)("Thumb"))) {   // 0x0062bc94
                        Thumb.ReadFromXMLSOM(xmlDocument);
                        break;
                    }
                }
            } while (((CXMLSOMDocumentBase*)&xmlDocument)->CursorNextSibling());   // 0x0058bdd0
        }
    }

    // MiddleTextureInfo
    ((CXMLSOMDocumentBase*)&xmlDocument)->GetValue(CXStr("MiddleTextureInfo"), MiddleTextureInfo);   // 0x0058c700; 0x0062bc80

    // MiddleTint (GuardMergeB)
    {
        GuardMergeB guard(&SavedCursors, (CXMLSOMDocumentBase*)&xmlDocument);
        if (((CXMLSOMDocumentBase*)&xmlDocument)->CursorPush()) {   // 0x0058bbd0
            do {
                CXMLSOMCursor* cur = &((CXMLSOMDocumentBase*)&xmlDocument)->Cursor();   // 0x0058b510 (definer returns CXMLSOMCursor&)
                if (cur->Node.Node == 0) {
                    void* p = CXMLSOMNode::operator new(0x50);   // 0x00591b00 (the definer, CXMLSOMNode::operator new)
                    CXMLSOMNode* o = p ? &((CXMLSOMNode*)p)->CXMLSOMNode::CXMLSOMNode() : 0;   // 0x0058b490 (the definer's CXMLSOMNode constructor, called explicitly)
                    cur->Node.Node = o;
                    o->RefCount = 1;
                }
                CXMLSOMNode* n = cur->Node.Node;
                if (n->NodeType == 0) {
                    cur = &((CXMLSOMDocumentBase*)&xmlDocument)->Cursor();   // 0x0058b510 (definer returns CXMLSOMCursor&)
                    if (cur->Node.Node == 0) {
                        void* p = CXMLSOMNode::operator new(0x50);   // 0x00591b00 (the definer, CXMLSOMNode::operator new)
                        CXMLSOMNode* o = p ? &((CXMLSOMNode*)p)->CXMLSOMNode::CXMLSOMNode() : 0;   // 0x0058b490 (the definer's CXMLSOMNode constructor, called explicitly)
                        cur->Node.Node = o;
                        o->RefCount = 1;
                    }
                    n = cur->Node.Node;
                    if (n->Name.operator==((unsigned char*)("MiddleTint"))) {   // 0x0062bc74
                        MiddleTint.ReadFromXMLSOM(xmlDocument);
                        break;
                    }
                }
            } while (((CXMLSOMDocumentBase*)&xmlDocument)->CursorNextSibling());   // 0x0058bdd0
        }
    }

    return true;
}
