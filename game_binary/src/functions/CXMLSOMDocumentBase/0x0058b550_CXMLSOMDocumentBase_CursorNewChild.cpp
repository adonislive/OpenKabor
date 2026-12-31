// 0x0058b550 CXMLSOMDocumentBase::CursorNewChild (Mac, MMOBUGS CursorNewChild()): appends a new child to the cursor's node and pushes
// a cursor onto it
// Source shape: the node checks and the cursor's node assignment are CXMLSOMNodePtr::Assure 0x0058b250 / operator= 0x0058b990 written
// inline (NodePtrView; the shared header declares them out of line), with reads that do nothing, 2 in Assure (0x0058b250's body) and 4 in operator= (0x0058b990's); with
// them the release is a call of CXMLSOMNode's scalar deleting destructor 0x0058b760, as eqgame (measured: the other counts
// tried are 2 to 18 bytes off; the same 4 in operator= give CursorSetPtr 0x0058b9f0's)
#pragma optimize("t", on)   // (kept-copy check): from the top, as the producer 0x0058b9f0
#include "CXMLSOMDocumentBase.h"
#include "CXMLSOMNode.h"
// the two locals below are the real CXMLSOMNodePtr / CXMLSOMCursor (were the stand-ins
// EntryRef / Entry, whose out-of-line dtors the unwind called instead of the binary's 0x004023b4 / 0x0040218e); the dtors
// inline here, the node's release in the form this file's stand-ins had
inline CXMLSOMNodePtr::~CXMLSOMNodePtr()   // 0x004023b4
{
    CXMLSOMNode* old = Node;
    if (old != 0) {
        old->RefCount = old->RefCount - 1;
        CXMLSOMNode* obj2 = Node;
        CXMLSOMNode* v = 0;
        if (obj2->RefCount <= 0 && (v = obj2) != 0) {
            v->CXMLSOMNode::~CXMLSOMNode();       // 0x004023da (qualified: a direct call; unqualified, the cursor's expansion calls ??_G with 0)
            CXMLSOMNode::operator delete(v);      // 0x00591c40
        }
    }
}
inline CXMLSOMCursor::~CXMLSOMCursor() {}   // 0x0040218e
inline void* __cdecl operator new(unsigned int, void* p) { return p; }
// Left on purpose: NodePtrView is CXMLSOMNodePtr with its Assure and operator= written inline, as the original inlines them here
// (the shared CXMLSOMNodePtr declares both out of line; see the note at the top)
struct NodePtrView {
    CXMLSOMNode* Node;   // +0x00 CXMLSOMNodePtr::Node
    void Assure() const
    {
        int d1 = (int)Node, d2 = (int)Node;
        if (Node == 0) {
            CXMLSOMNode* o = (CXMLSOMNode*)CXMLSOMNode::operator new(0x50);   // 0x00591b00
            o = o ? ::new ((void*)o) CXMLSOMNode : 0;            // 0x0058b490
            ((NodePtrView*)this)->Node = o;
            o->RefCount = 1;
        }
    }
    NodePtrView& operator=(const NodePtrView& s)
    {
        int e1 = (int)Node, e2 = (int)Node, e3 = (int)Node, e4 = (int)Node;
        if (this != &s) {
            s.Assure();
            if (Node != s.Node) {
                CXMLSOMNode* old = Node;
                if (old != 0) {
                    old->RefCount = old->RefCount - 1;
                    old = Node;
                    if (old->RefCount <= 0)
                        delete old;     // 0x0058b760 (the scalar deleting dtor)
                }
                Node = s.Node;
                if (Node != 0)
                    Node->RefCount = Node->RefCount + 1;
            }
        }
        return *this;
    }
};
#pragma optimize("t", on)
void CXMLSOMDocumentBase::CursorNewChild()   // 0x0058b550
{
    CXMLSOMNode** lastItem = &Cursor().Node.Node;   // 0x0058b510
    CXMLSOMNodePtr tempObject;   // was EntryRef

    ((NodePtrView*)lastItem)->Assure();

    CXMLSOMNode* o0 = *lastItem;
    int n0 = o0->Children.Count;
    ArrayClass2<CXMLSOMNodePtr>* s0 = &o0->Children;
    s0->SetElementIdx(n0, tempObject);   // 0x00592880
    CXMLSOMCursor collectionObject;

    ((NodePtrView*)lastItem)->Assure();

    int lastCnt = (*lastItem)->Children.Count;
    collectionObject.ChildIdx = lastCnt - 1;

    ((NodePtrView*)lastItem)->Assure();

    CXMLSOMNode* obj = *lastItem;
    int idx = collectionObject.ChildIdx;
    CXMLSOMNodePtr* childSlot = &obj->Children.Pages[idx >> obj->Children.PageShift][obj->Children.PageMask & idx];
    *(NodePtrView*)&collectionObject = *(NodePtrView*)childSlot;     // CXMLSOMNodePtr::operator= (inline)
    ArrayClass2<CXMLSOMCursor>* t = &CursorStack;   // the cursor stack
    int cnt = CursorStack.Count;
    if (cnt >= 0) {
        t->Assure(cnt + 1);   // 0x00592130
        if (t->Valid) {
            t->Count = cnt + 1;
        }
        if (t->Valid) {
            t->GetElementRefIdx(cnt) = collectionObject;   // 0x00592490, 0x00592430
        }
    }
}
#pragma optimize("", on)
