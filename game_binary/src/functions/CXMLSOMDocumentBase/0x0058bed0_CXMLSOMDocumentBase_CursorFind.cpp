#include "CXStr.h"   // first, before any optimize pragma: CXStr's out-of-line ~CXStr / copy ctor take the binary's /Os forms (CXStr checklist item 15)
// 0x0058bed0 CXMLSOMDocumentBase::CursorFind (Mac, MMOBUGS bool CursorFind(CXStr)): from the root (CursorInit 0x0058b2f0), walks the
// document in order (CursorNextInOrder 0x0058be80) to the first element named targetElementName; returns whether it found one
// Source shape: as CursorFieldFind 0x0058c5a0, but a missing node is made by new (its two arrays have destructors, so the block has an
// unwind state); the name is compared directly, not through a local copy
#include "Interlocked.h"

#pragma optimize("ty", on)


#include "CXMLSOMDocumentBase.h"
#include "CXMLSOMNode.h"
inline void* __cdecl operator new(unsigned int, void* p) { return p; }

// Left on purpose: a local look-alike of ArrayClass2 (its 0x1C bytes) with this function's own construction / copy forms;
// ArrayClass2.h's ctor, Reset and operator= are inline, and on it the sibling files tried change their code
// (XMLMerge 0x0058e4c0, the CParam ReadFromXMLSOM / WriteToXMLSOM files 0x005b8160 / 0x005b8450 / 0x005b2ca0 / 0x005b2fe0: measured).
struct HashTable {
    char pad[0x1c];
    HashTable(int cap) { int dsum = ((char*)this)[0] + ((char*)this)[1] + ((char*)this)[2] + ((char*)this)[3] + ((char*)this)[4] + ((char*)this)[5] + ((char*)this)[6] + ((char*)this)[7]; ((ArrayClass2<CXStr>*)this)->Init(cap); }   // 0x00592840; dsum = dead reads, which set the inlining: Element() and both HashTable(int) inline, ArrayClass2.h's init declined into its out-of-line copy as in the original (N=8; 4 inlines it, 16+ differs)
};


// Left on purpose: Element is CXMLSOMNode with its ctor written out inline on the look-alike arrays above, as this function builds
// the node (the shared CXMLSOMNode ctor is out of line, 0x0058b490); fields as CXMLSOMNode.h.
struct Element {
    int NodeType;     // +0x00
    volatile int Name;     // +0x04
    int Value;     // +0x08
    HashTable Attributes;  // +0x0c
    HashTable Children;  // +0x28
    int SourceFile;    // +0x44
    int SourceLine;    // +0x48
    int RefCount;    // +0x4c
    void* operator new(unsigned int sz) { return CXMLSOMNode::operator new(sz); } // 0x00591b00
    Element() : Name(0), Value(0), Attributes(0x20), Children(0x20)
    {
        SourceFile = 0;
        RefCount = 1;
        NodeType = 0;
        SourceLine = -1;
    }
};


bool CXMLSOMDocumentBase::CursorFind(CXStr targetElementName)   // 0x0058bed0
{
    CursorInit();                                               // 0x0058b2f0
    while (CursorNextInOrder()) {                               // 0x0058be80
        CXMLSOMNode** cur = &Cursor().Node.Node;                // 0x0058b510
        if (*cur == 0) {
            void* p = CXMLSOMNode::operator new(0x50);          // 0x00591b00
            CXMLSOMNode* n = p ? ::new (p) CXMLSOMNode : 0;     // 0x0058b490
            *cur = n;
            n->RefCount = 1;
        }
        CXMLSOMNode* sub = *cur;
        if (sub->NodeType == 0) {
            CXMLSOMNode** cur2 = &Cursor().Node.Node;           // 0x0058b510
            if (*cur2 == 0) {
                Element* e = new Element();
                *cur2 = (CXMLSOMNode*)e;
                e->RefCount = 1;
            }
            CXMLSOMNode* node = *cur2;
            if (node->Name == targetElementName) {
                return 1;
            }
        }
    }
    return 0;
}
