#include "CXMLSOMCursor.h"   // the cursor
// 0x0058b780 CXMLSOMDocumentBase::CursorNewSibling (Mac, MMOBUGS CursorNewSibling()): appends a new child to the cursor's parent and
// moves the cursor onto it
// Source shape: the node's destructor is inline here (the view Node), as eqgame; NodeRef is CXMLSOMNodePtr with its Assure 0x0058b250
// and operator= 0x0058b990 inline, with reads that do nothing, 2 in Assure (0x0058b250's body) and 4 in operator= (0x0058b990's); they give eqgame's mix of inline and
// out-of-line member destructors (CursorNewChild 0x0058b550's counts; measured: the other counts tried, 16 to 56 bytes more)
#include "CXMLSOMDocumentBase.h"
#include "CXMLSOMNode.h"
#pragma optimize("t", on)
inline void* __cdecl operator new(unsigned int, void* p) { return p; }

// the node's +0x0c / +0x28 members are the real ArrayClass2<CXMLSOMAttribute> / <CXMLSOMNodePtr> (were the
// stand-ins ObjColl_c / HT_c, whose dtors -- ((ArrayClass2<...>*)this)->Reset() -- the unwind called as ??1ObjColl_c / ??1HT_c
// instead of the binary's ~ArrayClass2 thunks 0x00402460 / 0x00402465); the body reads ht itself

// Left on purpose: Node is CXMLSOMNode as this file declares it, its dtor inline here as in the original (the shared header's is out
// of line, 0x004023da); its out-of-line copy ??1Node is one of this object's COMDATs, so the type keeps its name. Fields as CXMLSOMNode.h.
struct Node {              // 0x50 bytes, the 0x50-alloc object
    int      NodeType;     // +0x00
    CXStr    Name;         // +0x04
    CXStr    Value;        // +0x08
    ArrayClass2<CXMLSOMAttribute> Attributes;   // +0x0c (dtor: Reset 0x0040246a; out of line 0x00402460)
    ArrayClass2<CXMLSOMNodePtr>   Children;     // +0x28 (dtor: Reset 0x004024a4; out of line 0x00402465)
    CXStr    SourceFile;   // +0x44
    int      SourceLine;   // +0x48
    int      RefCount;     // +0x4c
    ~Node() {}
};

// Left on purpose: NodeRef is CXMLSOMNodePtr with its Assure and operator= inline (see the note at the top).
struct NodeRef {           // 4-byte ref holder (CXMLSOMNodePtr::Node)
    ::Node* Node;            // +0

    void Assure()   // 0x0058b250's body (CXMLSOMNodePtr::Assure), inline here
    {
        int d1 = (int)Node, d2 = (int)Node;
        if (Node == 0) {
            ::Node* p = (::Node*)CXMLSOMNode::operator new(0x50);            // 0x00591b00
            p = p ? (::Node*)::new ((void*)p) CXMLSOMNode : 0;             // 0x0058b490
            Node = p;
            p->RefCount = 1;
        }
    }

    NodeRef() { Node = 0; }
    NodeRef& operator=(const NodeRef& s)
    {
        int e1 = (int)Node, e2 = (int)Node, e3 = (int)Node, e4 = (int)Node;
        if (this != &s) {
            ((NodeRef&)s).Assure();
            ::Node* old = Node;
            if (old != s.Node) {
                if (old) {
                    old->RefCount = old->RefCount - 1;
                    ::Node* v = Node;
                    if (v->RefCount <= 0)
                        delete (CXMLSOMNode*)v;                  // ??_GCXMLSOMNode inline: 0x004023da + 0x00591c40
                }
                Node = s.Node;
                if (Node != 0)
                    Node->RefCount = Node->RefCount + 1;
            }
        }
        return *this;
    }
    ~NodeRef()
    {
        ::Node* v;
        if (Node != 0) {
            Node->RefCount = Node->RefCount - 1;
            if (Node->RefCount <= 0 && (v = Node) != 0) {
                v->~Node();
                CXMLSOMNode::operator delete(v);                         // 0x00591c40
            }
        }
    }
};
// the local tempObject is the real CXMLSOMNodePtr (was NodeRef, whose out-of-line dtor
// ??1NodeRef the unwind called instead of the binary's 0x004023b4); its dtor inline here in ~NodeRef's form
inline CXMLSOMNodePtr::~CXMLSOMNodePtr()   // 0x004023b4
{
    ::Node* v;
    if ((::Node*)Node != 0) {
        ((::Node*)Node)->RefCount = ((::Node*)Node)->RefCount - 1;
        if (((::Node*)Node)->RefCount <= 0 && (v = (::Node*)Node) != 0) {
            v->~Node();
            CXMLSOMNode::operator delete(v);                         // 0x00591c40
        }
    }
}

// CXMLSOMCursor: a cursor (CXMLSOMCursor: the node, then ChildIdx) as this function reads it next to NodeRef.

void CXMLSOMDocumentBase::CursorNewSibling()   // 0x0058b780
{
    NodeRef* parentNodePtr;
    CXMLSOMCursor* currentNodePtr;
    NodeRef* nodeRef;
    Node* parentNode;
    ArrayClass2<CXMLSOMNodePtr>* h;
    int count;

    parentNodePtr = (NodeRef*)&CursorParent();   // 0x0058b530

    CXMLSOMNodePtr tempObject;   // was NodeRef
    parentNodePtr->Assure();

    parentNode = parentNodePtr->Node;
    h = &parentNode->Children;
    count = h->Count;
    if (count >= 0) {
        h->Assure(count + 1);   // 0x00591dd0
        if (h->Valid != 0) {
            h->Count = count + 1;
        }
        if (h->Valid != 0) {
            h->GetElementRefIdx(count) = tempObject;   // 0x00591cd0, 0x0058b990
        }
    }
    currentNodePtr = &Cursor();   // 0x0058b510
    parentNodePtr->Assure();
    Node* nd = parentNodePtr->Node;
    int cnt = nd->Children.Count;
    currentNodePtr->ChildIdx = cnt - 1;
    parentNodePtr->Assure();
    {
        int idx = currentNodePtr->ChildIdx;
        nodeRef = (NodeRef*)&parentNodePtr->Node->Children.Pages[idx >> parentNodePtr->Node->Children.PageShift][parentNodePtr->Node->Children.PageMask & idx];
    }
    *(NodeRef*)currentNodePtr = *nodeRef;     // CXMLSOMNodePtr::operator= (inline)
}
#pragma optimize("", on)   // the template members VC6 makes at the end of the file (~ArrayClass2 / Reset copies) take the default state, as the producer 0x0058b070's (0x00402460 / 0x00402465 jmp Reset)
