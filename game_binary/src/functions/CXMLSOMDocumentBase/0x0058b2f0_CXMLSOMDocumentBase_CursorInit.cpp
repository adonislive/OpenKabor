// 0x0058b2f0 CXMLSOMDocumentBase::CursorInit (Mac, MMOBUGS CursorInit()): empties the cursor stack and pushes a cursor on the root
// (the root node made first when there is none)

#pragma optimize("t", on)
#include "CXMLSOMDocumentBase.h"
#include "CXMLSOMNode.h"
// the scope object below is the real CXMLSOMCursor (was the stand-in AutoCollRef,
// whose out-of-line dtor ??1AutoCollRef the unwind called instead of the binary's 0x0040218e); the two dtors inline here,
// the node's release in the form this file's ~AutoCollRef had
inline CXMLSOMNodePtr::~CXMLSOMNodePtr()   // 0x004023b4
{
    if (Node) {
        int refcount = Node->RefCount;
        refcount--;
        Node->RefCount = refcount;
        int rc = Node->RefCount;
        if (rc <= 0) {
            CXMLSOMNode* obj2 = Node;
            if (obj2) {
                obj2->~CXMLSOMNode();          // 0x004023da
                CXMLSOMNode::operator delete(obj2);     // 0x00591c40
            }
        }
    }
}
inline CXMLSOMCursor::~CXMLSOMCursor() {}   // 0x0040218e





void CXMLSOMDocumentBase::CursorInit()   // 0x0058b2f0
{
    ArrayClass2<CXMLSOMCursor>* htp = &CursorStack;
    // the cursor stack emptied: its pages (8-byte cursors), then the page table
    int i = 0;
    int bound = htp->PageCount;
    if (bound > 0) {
        do {
            delete[] htp->Pages[i];
            bound = htp->PageCount;
        } while (++i < bound);
    }
    bound = (int)htp->Pages;
    ::operator delete((void*)bound);  // 0x005c63b3
    htp->Pages = 0;
    htp->PageCount = 0;
    htp->Count = 0;

    // a cursor on the root (CXMLSOMNodePtr::operator= 0x0058b990's body inline)
    CXMLSOMCursor ref;   // was AutoCollRef
    ref.ChildIdx = -1;
    {
        CXMLSOMNode** loc = &Root.Node;
        if (&ref.Node.Node != loc) {
            if (*loc == 0) {
                *loc = new CXMLSOMNode;   // 0x00591b00, 0x0058b490
                (*loc)->RefCount = 1;
            }
            CXMLSOMNode* old = ref.Node.Node;
            CXMLSOMNode* newObj = *loc;
            if (old != newObj) {
                if (old) {
                    int refcount = old->RefCount;
                    refcount--;
                    old->RefCount = refcount;
                    int rc = ref.Node.Node->RefCount;
                    if (rc <= 0) {
                        CXMLSOMNode* obj2 = ref.Node.Node;
                        if (obj2) {
                            obj2->~CXMLSOMNode();          // 0x004023da
                            CXMLSOMNode::operator delete(obj2);     // 0x00591c40
                        }
                    }
                }
                CXMLSOMNode* src = *loc;
                ref.Node.Node = src;
                if (src) {
                    src->RefCount++;
                }
            }
        }
    }

    // pushed: Assure 0x00592130 to one more, then the copy
    int oldCount = htp->Count;
    if (oldCount >= 0) {
        htp->Assure(oldCount + 1);   // 0x00592130
        if (htp->Valid) htp->Count = oldCount + 1;
        if (htp->Valid) {
            htp->Pages[oldCount >> htp->PageShift][htp->PageMask & oldCount] = ref;   // 0x00592430
        }
    }
}
