class CXMLSOMDocument;   // the virtual document parameter (CXMLData.h)
#include "CParamSpellGem.h"
#include "CParamControl.h"
// 0x005bdc30 CParamSpellGem::ReadFromXMLSOM (Mac, MMOBUGS EQClasses.h:3441): reads the CParamControl part
// (CParamControl::ReadFromXMLSOM 0x005bad10); then, with the document's cursor stack saved in SavedCursors (the guard; copied back at
// scope end, its dtor's out-of-line copy 0x005b2ef0), steps through the child nodes (CursorPush 0x0058bbd0,
// CursorNextSibling 0x0058bdd0) and reads the first "SpellGemDrawTemplate" element
// (CParamSpellGemDrawTemplate::ReadFromXMLSOM 0x005b59f0); then the spell icon offsets (CXMLSOMDocumentBase::GetValue 0x0058c8a0);
// returns true

#pragma optimize("t", on)

#include "CXMLSOMNode.h"   // the real class

#include "CXStr.h"
#include "CXMLSOMCursor.h"
#include "ArrayClass2.h"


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

// ctor = front copy (xmlDoc+8 -> this+0x11c), dtor = back copy (this+0x11c -> xmlDoc+8)
// Left on purpose: MergeGuard is this function's local copy of the XML cursor-stack copy guard (its ctor and dtor copy the class's
// ArrayClass2<CXMLSOMCursor> and the document's CursorStack both ways), not a view of ArrayClass2: it reaches both arrays as
// ArrayClass2<CXMLSOMCursor> (the document's as &doc->CursorStack), in the written-out forms this function's code needs; the guard class belongs to the XML family.
#include "CXMLSOMDocument.h"   // the document (its cursor members, CursorStack and GetValue 0x0058c8a0 are CXMLSOMDocumentBase's)
struct MergeGuard {
    ArrayClass2<CXMLSOMCursor>* host;   // +0x00 = this+0x11c
    CXMLSOMDocumentBase* doc;    // +0x04 = xmlDocument
    MergeGuard(ArrayClass2<CXMLSOMCursor>* h, CXMLSOMDocumentBase* d) : host(h), doc(d) {
        int dc = ((char*)this)[0] + ((char*)this)[1] + ((char*)this)[2] + ((char*)this)[3] + ((char*)this)[4] + ((char*)this)[5] + ((char*)this)[6] + ((char*)this)[7] + ((char*)this)[8] + ((char*)this)[9] + ((char*)this)[10] + ((char*)this)[11] + ((char*)this)[12] + ((char*)this)[13] + ((char*)this)[14] + ((char*)this)[15];   // inline-cost knob (dead reads, DCE'd)
        ArrayClass2<CXMLSOMCursor>* dest = host;
        ArrayClass2<CXMLSOMCursor>* src  = &doc->CursorStack;
        if (dest != src) {
            dest->Assure(0);   // 0x00592130
            if (dest->Pages != 0) dest->Count = 0;
            if (src->Count != 0) {
                dest->Assure(src->Count);   // 0x00592130
                if (dest->Valid) {
                    for (int i = 0; i < src->Count; i++) {
                        dest->GetElementRefIdx(i).operator=(src->GetElementRefIdx(i));   // 0x00592490 (2), 0x00592430
                    }
                }
                dest->Count = src->Count;
            }
        }
    }
    ~MergeGuard() {
        ArrayClass2<CXMLSOMCursor>* sHash   = host;
        ArrayClass2<CXMLSOMCursor>* xmlHash = &doc->CursorStack;
        int i;
        if (xmlHash != sHash) {
            xmlHash->Assure(0);   // 0x00592130
            if (xmlHash->Pages != 0) xmlHash->Count = 0;
            if (sHash->Count != 0) {
                xmlHash->Assure(sHash->Count);   // 0x00592130
                if (xmlHash->Valid) {
                    i = 0;
                    if (sHash->Count > 0) do {
                        CXMLSOMCursor* se = &sHash->Pages[i >> sHash->PageShift][sHash->PageMask & i];
                        ArrayClass2<CXMLSOMCursor>* destHash = (ArrayClass2<CXMLSOMCursor>*)((char*)xmlHash);
                        CXMLSOMCursor* de = &destHash->Pages[i >> destHash->PageShift][destHash->PageMask & i];
                        de->Node = se->Node;   // 0x0058b990 (a call in the main, inline in the copy 0x005b2ef0)
                        de->ChildIdx = se->ChildIdx;
                        i++;
                    } while (i < sHash->Count);
                }
                xmlHash->Count = sHash->Count;
            }
        }
    }
};

// Left on purpose: a local look-alike of ArrayClass2 (its 0x1C bytes) with this function's own construction / copy forms;
// ArrayClass2.h's ctor, Reset and operator= are inline, and on it the sibling files tried change their code
// (XMLMerge 0x0058e4c0, the CParam ReadFromXMLSOM / WriteToXMLSOM files 0x005b8160 / 0x005b8450 / 0x005b2ca0 / 0x005b2fe0: measured).
struct ElemHash {
    char pad[0x1c];
    ElemHash(int cap) { int dsum = ((char*)this)[0] + ((char*)this)[1] + ((char*)this)[2] + ((char*)this)[3] + ((char*)this)[4] + ((char*)this)[5] + ((char*)this)[6] + ((char*)this)[7] + ((char*)this)[8] + ((char*)this)[9] + ((char*)this)[10] + ((char*)this)[11]; ((ArrayClass2<CXStr>*)this)->Init(cap); }   // 0x00592840; dsum = dead reads, the inline-budget knob: ArrayClass2.h's init declined into its out-of-line copy as in the original (N=12; sweep 0 700 B, 4 678 B, 8 678 B, 12 identical, 16 identical, 20 diff +0x0121, 24 diff +0x0121, 32 diff +0x0121)
};


// Left on purpose (measured): CollObj is CXMLSOMNode (a node) in this file's own form; as CXMLSOMNode (its header's fields at
// the same offsets) this function's code changes.
// It also carries inline member bodies that this function's code expands.
struct CollObj {
    int NodeType;             // +0x00
    volatile int Name;    // +0x04
    int Value;             // +0x08
    ElemHash Attributes;        // +0x0c
    ElemHash Children;        // +0x28
    int SourceFile;             // +0x44
    int SourceLine;             // +0x48
    int RefCount;             // +0x4c
    void* operator new(unsigned int n) { return CXMLSOMNode::operator new(n); }   // 0x00591b00 (the definer, CXMLSOMNode::operator new)
    CollObj() : Name(0), Value(0), Attributes(0x20), Children(0x20)
    {
        SourceFile = 0;
        RefCount = 1;
        NodeType = 0;
        SourceLine = -1;
    }
};


bool CParamSpellGem::ReadFromXMLSOM(CXMLSOMDocument& xmlDocument)   // 0x005bdc30
{
    CParamControl::ReadFromXMLSOM(xmlDocument); // 0x005bad10

    {
        MergeGuard g(&SavedCursors, &xmlDocument);
        if (xmlDocument.CursorPush()) {   // 0x0058bbd0
            do {
                CXMLSOMCursor* cur = &xmlDocument.Cursor();   // 0x0058b510 (definer returns CXMLSOMCursor&)
                if (cur->Node.Node == 0) {
                    void* p = CXMLSOMNode::operator new(0x50);   // 0x00591b00 (the definer, CXMLSOMNode::operator new)
                    CXMLSOMNode* n = p ? &((CXMLSOMNode*)p)->CXMLSOMNode::CXMLSOMNode() : 0;   // 0x0058b490 (the definer's CXMLSOMNode constructor, called explicitly)
                    cur->Node.Node = n;
                    n->RefCount = 1;
                }
                CXMLSOMNode* sub = cur->Node.Node;
                if (sub->NodeType == 0) {
                    CXMLSOMCursor* cur2 = &xmlDocument.Cursor();   // 0x0058b510 (definer returns CXMLSOMCursor&)
                    if (cur2->Node.Node == 0) {
                        CollObj* e = new CollObj();
                        cur2->Node.Node = (CXMLSOMNode*)e;
                        e->RefCount = 1;
                    }
                    CXMLSOMNode* node = cur2->Node.Node;
                    if (node->Name.operator==((unsigned char*)"SpellGemDrawTemplate")) {   // 0x0062ba0c
                        CParamSpellGemDrawTemplate* tmpl = &SpellGemDrawTemplate;
                        tmpl->ReadFromXMLSOM(xmlDocument);   // vtable slot 4 (CParamSpellGemDrawTemplate::ReadFromXMLSOM 0x005b59f0)
                        break;
                    }
                }
            } while (xmlDocument.CursorNextSibling());   // 0x0058bdd0
        }
    }

    xmlDocument.GetValue(CXStr("SpellIconOffsetX"), SpellIconOffsetX);   // 0x0058c8a0; 0x0062bf90
    xmlDocument.GetValue(CXStr("SpellIconOffsetY"), SpellIconOffsetY);   // 0x0058c8a0; 0x0062bf7c
    return true;
}
