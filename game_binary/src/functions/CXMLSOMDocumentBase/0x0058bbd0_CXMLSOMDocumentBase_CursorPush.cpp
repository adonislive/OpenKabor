// 0x0058bbd0 CXMLSOMDocumentBase::CursorPush (Mac, MMOBUGS bool CursorPush()): when the cursor's node has children, pushes a cursor
// on its first child onto the cursor stack and returns 1; else 0
// Source shape: CXMLSOMNodePtr::Assure 0x0058b250 inline at its three sites, the middle node assignment inline and the last one a call
// of CXMLSOMNodePtr::operator= 0x0058b990, as eqgame
#pragma optimize("", on)
#pragma optimize("t", on)

#include "CXMLSOMDocumentBase.h"
#include "CXMLSOMNode.h"
// the temporary below is the real CXMLSOMCursor (was the stand-in SlotRef, whose
// out-of-line dtor ??1SlotRef the unwind called instead of the binary's 0x0040218e); the two dtors inline here, the node's
// release in the form this file's ~SlotRef had
inline CXMLSOMNodePtr::~CXMLSOMNodePtr()   // 0x004023b4
{
    CXMLSOMNode* old = this->Node;
    if (old) {
        old->RefCount = old->RefCount - 1;
        CXMLSOMNode* obj2 = this->Node;
        CXMLSOMNode* v = 0;
        if (obj2->RefCount <= 0 && (v = obj2) != 0) {
            v->~CXMLSOMNode();                    // 0x004023da
            CXMLSOMNode::operator delete(v);      // 0x00591c40
        }
    }
}
inline CXMLSOMCursor::~CXMLSOMCursor() {}   // 0x0040218e
inline void* __cdecl operator new(unsigned int, void* p) { return p; }

// Left on purpose: SlotRef is CXMLSOMCursor with CXMLSOMNodePtr::Assure written inline (Assure 0x0058b250 below): the original inlines
// it at its three sites here, where the shared CXMLSOMNodePtr declares it out of line (0x0058b250).
struct SlotRef {
    CXMLSOMNode* Node;   // +0 (CXMLSOMCursor::Node's pointer)
    int   ChildIdx;      // +4

    SlotRef() { Node = 0; }

    void Assure()   // 0x0058b250 (inline)
    {
        if (this->Node == 0) {
            CXMLSOMNode* mem = (CXMLSOMNode*)CXMLSOMNode::operator new(0x50);   // 0x00591b00
            CXMLSOMNode* p = mem ? ::new ((void*)mem) CXMLSOMNode : 0;           // 0x0058b490
            this->Node = p;
            p->RefCount = 1;
        }
    }

    // (the never-called stand-in SlotRef::g_0x0058b990 removed; as the UI /INCLUDE key it kept 128 B in the exe)

};

bool CXMLSOMDocumentBase::CursorPush()   // 0x0058bbd0
{
    SlotRef* currentItem = (SlotRef*)&Cursor();   // 0x0058b510
    currentItem->Assure();   // 0x0058b250

    if (currentItem->Node->Children.Count == 0)
        return 0;

    CXMLSOMCursor tempItem;   // was SlotRef
    tempItem.ChildIdx = 0;

    currentItem->Assure();   // 0x0058b250

    SlotRef* src = (SlotRef*)(currentItem->Node->Children.Pages[0 >> currentItem->Node->Children.PageShift]);

    // the middle node assignment, CXMLSOMNodePtr::operator= 0x0058b990's body, inline
    if ((SlotRef*)&tempItem != src) {
        src->Assure();   // 0x0058b250
        CXMLSOMNode* old = ((SlotRef*)&tempItem)->Node;
        if (old != src->Node) {
            if (old) {
                old->RefCount = old->RefCount - 1;
                CXMLSOMNode* obj2 = ((SlotRef*)&tempItem)->Node;
                CXMLSOMNode* v = 0;
                if (obj2->RefCount <= 0 && (v = obj2) != 0) {
                    v->~CXMLSOMNode();     // 0x004023da
                    CXMLSOMNode::operator delete(v);         // 0x00591c40
                }
            }
            CXMLSOMNode* s2 = src->Node;
            ((SlotRef*)&tempItem)->Node = s2;
            if (s2) {
                s2->RefCount = s2->RefCount + 1;
            }
        }
    }

    int idx = CursorStack.Count;
    ArrayClass2<CXMLSOMCursor>* t = &CursorStack;   // the cursor stack
    if (idx >= 0) {
        t->Assure(idx + 1);   // 0x00592130
        if (t->Valid)
            t->Count = idx + 1;
        if (t->Valid) {
            CXMLSOMCursor* dest = &t->Pages[idx >> t->PageShift][t->PageMask & idx];
            dest->Node = tempItem.Node;   // 0x0058b990 (called)
            dest->ChildIdx = tempItem.ChildIdx;
        }
    }
    return 1;
}
#pragma optimize("", on)
