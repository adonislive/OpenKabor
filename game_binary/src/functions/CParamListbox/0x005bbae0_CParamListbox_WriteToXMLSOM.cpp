class CXMLSOMDocument;   // the virtual document parameter (CXMLData.h)
#include "CXMLSOMDocument.h"   // the document (its cursor members and CursorStack are CXMLSOMDocumentBase's)
#include "CParamControl.h"
// 0x005bbae0 CParamListbox::WriteToXMLSOM (Mac, MMOBUGS EQClasses.h:3268): writes the CParamControl part
// (CParamControl::WriteToXMLSOM 0x005bae30); then, with the document's cursor stack saved in SavedCursors (the guard; copied back at
// scope end, its dtor's out-of-line copy 0x005b2ef0), adds a node named "Columns" per column (CursorNewChild 0x0058b550, then
// CursorNewSibling 0x0058b780) and writes the column into it (CParamListboxColumn::WriteToXMLSOM 0x005bb1e0); then OwnerDraw
// (CXMLSOMDocumentBase::SetValue 0x0058d370); returns true
#include "Interlocked.h"

#pragma optimize("t", on)

#include "CXMLSOMNode.h"   // the real class


__forceinline unsigned int cpyv(unsigned int v) { return v; }

// ---- CXStr for the final "OwnerDraw" by-value property set ----
#include "CXStr.h"

// ---- block3 reference-counted entry copy ----
#include "CXMLSOMNodePtr.h"   // CXMLSOMNodePtr
// Left on purpose (measured): HashEntry is CXMLSOMCursor (a cursor (the node pointer + the child index)) in this file's own form; as CXMLSOMCursor (its header's fields at
// the same offsets) the file does not compile (C2039: 'CursorAssign' : is not a member of 'CXMLSOMCursor').
// It also carries inline member bodies (with their dead-read knobs) that this function's code expands.
struct HashEntry {   // the 8-byte element (CXMLSOMCursor: the node pointer + the index)
    CXMLSOMNodePtr Node;   // +0
    int ChildIdx;    // +4
    HashEntry& CursorAssign(const HashEntry& other)   // 0x00592430's body (CXMLSOMCursor::operator=): the node assign + the index
    {
        *(CXMLSOMNodePtr*)this = *(const CXMLSOMNodePtr*)&other;   // 0x0058b990
        ChildIdx = other.ChildIdx;
        return *this;
    }
};
// ~BlockGuard = HashTbl::operator= -> HashEntry::CursorAssign -> HashEntry::operator=, all inline: the out-of-line
// ~BlockGuard inlines all three (the binary's 0x005b2ef0); in the main's expansion the knob below makes the last one a call
// (0x0058b990), as the original's.
inline CXMLSOMNodePtr& CXMLSOMNodePtr::operator=(const CXMLSOMNodePtr& other)   // 0x0058b990 (the real member, file-local inline)
{
    CXMLSOMNodePtr* self = this;
    const CXMLSOMNodePtr* source = &other;
    int dk = ((char*)this)[0] + ((char*)this)[1] + ((char*)this)[2] + ((char*)this)[3] + ((char*)this)[4] + ((char*)this)[5] + ((char*)this)[6] + ((char*)this)[7] + ((char*)this)[8] + ((char*)this)[9] + ((char*)this)[10] + ((char*)this)[11] + ((char*)this)[12] + ((char*)this)[13] + ((char*)this)[14] + ((char*)this)[15] + ((char*)this)[16] + ((char*)this)[17] + ((char*)this)[18] + ((char*)this)[19] + ((char*)this)[20] + ((char*)this)[21] + ((char*)this)[22] + ((char*)this)[23] + ((char*)this)[24] + ((char*)this)[25] + ((char*)this)[26] + ((char*)this)[27] + ((char*)this)[28] + ((char*)this)[29] + ((char*)this)[30] + ((char*)this)[31] + ((char*)this)[32] + ((char*)this)[33] + ((char*)this)[34] + ((char*)this)[35] + ((char*)this)[36] + ((char*)this)[37] + ((char*)this)[38] + ((char*)this)[39];   // inline-cost knob (dead reads, DCE'd)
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

// ---- the hashtable at this+0x108 and src+8 ----
// Left on purpose (measured): HashTbl is this function's own form of its class's ArrayClass2<CXMLSOMCursor> member (the saved
// cursors), with the inline member bodies this function expands. Typed on ArrayClass2.h's template in its place (the element type kept, the
// fields renamed, its own members dropped for the header's), this file's code changes: its first code section is 480 bytes, not 624.
struct HashTbl {
    int PageSize;               // +0
    int PageMask;             // +4
    int PageShift;            // +8
    HashEntry** Pages;  // +0xc
    int Count;            // +0x10
    int PageCount;              // +0x14
    char Valid;            // +0x18
    HashTbl& operator=(const HashTbl& other);   // 0x00592040's body (ArrayClass2<CXMLSOMCursor>::operator=), inline below
};
inline HashTbl& HashTbl::operator=(const HashTbl& other)   // 0x00592040's body
{
    HashTbl* d2 = this;
    HashTbl* s2 = (HashTbl*)&other;
    if (d2 != s2) {
        ((ArrayClass2<CXMLSOMCursor>*)(d2))->Assure(0);   // 0x00592130
        if (d2->Pages != 0)
            d2->Count = 0;
        if (s2->Count != 0) {
            ((ArrayClass2<CXMLSOMCursor>*)(d2))->Assure(s2->Count);   // 0x00592130
            if (d2->Valid != 0) {
                HashEntry** sb = 0;
                int i = 0;
                int k = 0;
                if (s2->Count > 0) {
                    do {
                        sb = s2->Pages;
                        HashEntry* se = &sb[k >> s2->PageShift][k & s2->PageMask];
                        HashEntry* de = &d2->Pages[i >> d2->PageShift][d2->PageMask & i];
                        de->CursorAssign(*se);   // 0x00592430
                        i++;
                        k++;
                    } while (i < s2->Count);
                }
            }
            d2->Count = s2->Count;
        }
    }
    return *this;
}



// ---- the collection node object created via new (0x50 bytes) ----
// Left on purpose: a local look-alike of ArrayClass2 (its 0x1C bytes) with this function's own construction / copy forms;
// ArrayClass2.h's ctor, Reset and operator= are inline, and on it the sibling files tried change their code
// (XMLMerge 0x0058e4c0, the CParam ReadFromXMLSOM / WriteToXMLSOM files 0x005b8160 / 0x005b8450 / 0x005b2ca0 / 0x005b2fe0: measured).
struct ElemHT {
    char pad[0x1c];
    ElemHT(int cap) { int dsum = ((char*)this)[0] + ((char*)this)[1] + ((char*)this)[2] + ((char*)this)[3] + ((char*)this)[4] + ((char*)this)[5] + ((char*)this)[6] + ((char*)this)[7]; ((ArrayClass2<CXStr>*)this)->Init(cap); }   // 0x00592840; dsum = dead reads, the inline-budget knob: ArrayClass2.h's init declined into its out-of-line copy as in the original (N=8; sweep 0 664 B, 4 656 B, 8 identical, 12 identical, 16 615 B, 20 615 B, 24 615 B, 32 615 B)
};
struct Element {
    int NodeType;     // +0
    volatile int Name;     // +4
    int Value;     // +8
    ElemHT Attributes;     // +0xc
    ElemHT Children;     // +0x28
    int SourceFile;    // +0x44
    int SourceLine;    // +0x48
    int RefCount;    // +0x4c
    void* operator new(unsigned int sz) { return CXMLSOMNode::operator new(sz); }   // 0x00591b00 (the definer, CXMLSOMNode::operator new)
    Element() : Name(0), Value(0), Attributes(0x20), Children(0x20) {
        SourceFile = 0;
        RefCount = 1;
        NodeType = 0;
        SourceLine = -1;
    }
};



// ---- Guard: the ctor copies the document's cursor stack into SavedCursors, the dtor (its out-of-line copy 0x005b2ef0) copies it back
// Left on purpose: BlockGuard is one of this function's local copies of the XML cursor-stack guard (CXMLSOMCursorSave's job: the
// document's cursor stack saved, then copied back at scope end); each guard here expands its own ctor / dtor body inline,
// with its own dead-read knob, which no single class gives (CXMLSOMCursorSave.h declares only the out-of-line dtor 0x0058c480).
struct BlockGuard {
    HashTbl* host;   // +0  = (HashTbl*)&this->CursorStack
    CXMLSOMDocumentBase* doc;        // +4  = the document
    BlockGuard(HashTbl* h, CXMLSOMDocumentBase* d) : host(h), doc(d) {
        HashTbl* dstH = host;
        HashTbl* srcH = (HashTbl*)&doc->CursorStack;
        if (dstH != srcH) {
            ((ArrayClass2<CXMLSOMCursor>*)(dstH))->CXMLSOMNode_resizeHashTable(0);
            int c = srcH->Count;
            if (c != 0) {
                ((ArrayClass2<CXMLSOMCursor>*)(dstH))->Assure(c);   // 0x00592130
                if (dstH->Valid) {
                    int i = 0;
                    while (i < srcH->Count) {
                        ((ArrayClass2<CXMLSOMCursor>*)dstH)->GetElementRefIdx(i).operator=(((ArrayClass2<CXMLSOMCursor>*)srcH)->GetElementRefIdx(i));   // 0x00592490 (2), 0x00592430
                        i++;
                    }
                }
                dstH->Count = srcH->Count;
            }
        }
    }
    ~BlockGuard() {
        (*(HashTbl*)&doc->CursorStack) = *host;   // 0x00592040's body inline (the binary's 0x005b2ef0)
    }
};

#include "CParamListbox.h"   // this class
__forceinline void applyStyles(CParamListbox* p, CXMLSOMDocument* s)
{
    int srow = 0;
    unsigned int mk = 0;
    int index = 0;
    char isFirst = 1;
    int sh;
    int scol = 0;
    CParamListboxColumn** sbk = 0;
    if (p->Columns.Count > 0) {
        do {
            if (isFirst) {
                isFirst = 0;
                s->CursorNewChild();   // 0x0058b550
            } else {
                s->CursorNewSibling();   // 0x0058b780
            }
            CXMLSOMCursor* itemPtr = &s->Cursor();   // 0x0058b510 (definer returns CXMLSOMCursor&)
            if (itemPtr->Node.Node == 0) {
                Element* e = new Element();
                itemPtr->Node.Node = (CXMLSOMNode*)e;
                e->RefCount = 1;
            }
            CXMLSOMNode* node = itemPtr->Node.Node;
            ((CXStr*)((&node->Name)))->operator=("Columns"); // 0x00576190; 0x0062beb0
            sh = p->Columns.PageShift;
            mk = p->Columns.PageMask;
            srow = index >> sh;
            sbk = p->Columns.Pages;
            scol = index & mk;
            CParamListboxColumn* se = &sbk[srow][scol];
            se->WriteToXMLSOM(*s);   // vtable slot 5 (CParamListboxColumn::WriteToXMLSOM 0x005bb1e0)
            index++;
        } while (index < p->Columns.Count);
    }
}


bool CParamListbox::WriteToXMLSOM(CXMLSOMDocument& doc)   // 0x005bbae0
{
    CParamControl::WriteToXMLSOM(doc); // 0x005bae30

    {
        // ctor = block1 (forward hash copy source->this); dtor = block3 (reverse refcount copy this->source).
        BlockGuard guard((HashTbl*)&SavedCursors, &doc);

        // ---- Middle loop: build style collection ----
        applyStyles(this, &doc);
    }  // ~BlockGuard: inline here on the normal path; its out-of-line copy 0x005b2ef0 on the EH unwind

    // ---- Final: set "OwnerDraw" boolean property by value ----
    doc.SetValue(CXStr("OwnerDraw"), OwnerDraw); // 0x0058d370; 0x0062bea4
    return 1;
}
#pragma optimize("", on)
