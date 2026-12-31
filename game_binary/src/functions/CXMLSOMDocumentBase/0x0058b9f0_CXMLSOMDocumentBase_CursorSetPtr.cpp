// 0x0058b9f0 CXMLSOMDocumentBase::CursorSetPtr (Mac, MMOBUGS CursorSetPtr(CXMLSOMNodePtr)): the cursor's slot in its parent's child
// array takes the node, then the cursor takes the slot
// Left on purpose: eqgame inlines CXMLSOMNodePtr's Assure / operator= / destructor here (0x0058b250 / 0x0058b990 /
// 0x004023b4, out of line in CXMLSOMNodePtr.h), so this file keeps its own CXMLSOMNodePtr with them inline
// Source shape: operator='s four reads that do nothing make the second assignment's release a call of CXMLSOMNode's scalar deleting
// destructor 0x0058b760, as eqgame (measured: 2 reads 2 bytes more, 6 reads 7 fewer, none 9 more with both inline)
#pragma optimize("", on)
#pragma optimize("t", on)

inline void* __cdecl operator new(unsigned int, void* p) { return p; }
#include "ArrayClass2.h"   // the node's child array
class CXMLSOMNodePtr;
// Left on purpose (measured): this file's own CXMLSOMNode, with the members it uses named as CXMLSOMNode.h; with CXMLSOMNode.h in its place the file does not compile (C2011: 'CXMLSOMNodePtr': 'class' type redefinition).
class CXMLSOMNode {           // this file's CXMLSOMNode (CXMLSOMNode.h's members as declared there; the fields this function reads)
public:
    static void* __cdecl operator new(unsigned int size);      // 0x00591b00
    static void __cdecl operator delete(void* p);              // 0x00591c40
    CXMLSOMNode();                                             // 0x0058b490
    ~CXMLSOMNode();                                            // 0x004023da
    char  pad0[0x28];
    ArrayClass2<CXMLSOMNodePtr> Children;   // +0x28
    char  pad1[0x4c - (0x28 + 0x1c)];
    int   RefCount;                         // +0x4c
};

// Left on purpose (measured): this file's own CXMLSOMNodePtr, with the members it uses named as CXMLSOMNodePtr.h; with CXMLSOMNodePtr.h in its place the object's first code section is 176 bytes, not 464.
class CXMLSOMNodePtr {         // this file's CXMLSOMNodePtr (see above): 4 bytes, the node
public:
    CXMLSOMNode* Node;    // +0

    void Assure() const                                            // 0x0058b250's body, inline here
    {
        if (Node == 0) {
            CXMLSOMNode* mem = (CXMLSOMNode*)CXMLSOMNode::operator new(0x50);   // 0x00591b00
            CXMLSOMNode* p = mem ? ::new ((void*)mem) CXMLSOMNode : 0;          // 0x0058b490
            ((CXMLSOMNodePtr*)this)->Node = p;
            p->RefCount = 1;
        }
    }

    CXMLSOMNodePtr& operator=(const CXMLSOMNodePtr& s)
    {
        int d1 = (int)Node, d2 = (int)Node, d3 = (int)Node, d4 = (int)Node;
        if (this != &s) {
            s.Assure();
            CXMLSOMNode* old = Node;
            if (old != s.Node) {
                if (old) {
                    old->RefCount = old->RefCount - 1;
                    CXMLSOMNode* v = Node;
                    if (v->RefCount <= 0)
                        delete v;
                }
                Node = s.Node;
                if (Node)
                    Node->RefCount = Node->RefCount + 1;
            }
        }
        return *this;
    }
    ~CXMLSOMNodePtr()
    {
        CXMLSOMNode* old = Node;
        if (old) {
            old->RefCount = old->RefCount - 1;
            CXMLSOMNode* v = Node;
            if (v->RefCount <= 0)
                delete v;
        }
    }
};

// Left on purpose (measured): this file's own CXMLSOMCursor, with the members it uses named as CXMLSOMCursor.h; with CXMLSOMCursor.h in its place the file does not compile (C2011: 'CXMLSOMNodePtr': 'class' type redefinition).
class CXMLSOMCursor {          // this file's CXMLSOMCursor (CXMLSOMCursor.h's members)
public:
    CXMLSOMNodePtr Node;       // +0
    int ChildIdx;              // +4
};

class CXMLSOMDocumentBase {   // this file's view of CXMLSOMDocumentBase.h (its members as declared there)
public:
    CXMLSOMCursor& Cursor();                                   // 0x0058b510
    CXMLSOMCursor& CursorParent();                             // 0x0058b530
    void CursorSetPtr(CXMLSOMNodePtr ptr);                     // 0x0058b9f0
};
void CXMLSOMDocumentBase::CursorSetPtr(CXMLSOMNodePtr nodePtr)   // 0x0058b9f0
{
    CXMLSOMNodePtr* parentNode = &CursorParent().Node;   // 0x0058b530
    CXMLSOMCursor*  cursor = &Cursor();          // 0x0058b510
    parentNode->Assure();
    CXMLSOMNode* n = parentNode->Node;
    int key = cursor->ChildIdx;
    CXMLSOMNodePtr* slot = &n->Children.Pages[key >> n->Children.PageShift][n->Children.PageMask & key];
    *slot = nodePtr;
    parentNode->Assure();
    CXMLSOMNode* n2 = parentNode->Node;
    CXMLSOMNodePtr* slot2 = &n2->Children.Pages[cursor->ChildIdx >> n2->Children.PageShift][n2->Children.PageMask & cursor->ChildIdx];
    cursor->Node = *slot2;
}
#pragma optimize("", on)
