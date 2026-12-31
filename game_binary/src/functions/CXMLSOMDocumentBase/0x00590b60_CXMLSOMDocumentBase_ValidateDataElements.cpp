// 0x00590b60 CXMLSOMDocumentBase::ValidateDataElements -- an element type without attributes: error on any child
// member function (its CXMLSOMElementType& is unused), inline SEH (/Ot), CXStr copy+dtor
#include "Interlocked.h"
#include "CXMLSOMDocumentBase.h"
#include "CXMLSOMNode.h"
inline void* __cdecl operator new(unsigned int, void* p) { return p; }
// Left on purpose: this file's CXMLSOMCursorTraverseChildren with its ctor and dtor inline, as the original inlines both here (the
// shared header has no ctor and declares the dtor out of line, 0x0058e4b0); fields as CXMLSOMCursorSave.h.
struct CXMLSOMCursorTraverseChildren {              // the children walk (CXMLSOMCursorTraverseChildren, inlined here as in the original)   //: was Scope_b60, the real name, so its pick-any dtor copy is discarded by name
    char Pushed;                // +0
    char AtFirstChild;          // +1
    CXMLSOMDocumentBase* Document;   // +4
    CXMLSOMCursorTraverseChildren(CXMLSOMDocumentBase* d);
    ~CXMLSOMCursorTraverseChildren();
};
inline CXMLSOMCursorTraverseChildren::CXMLSOMCursorTraverseChildren(CXMLSOMDocumentBase* d)
{
    Document = d;
    Pushed = d->CursorPush();   // 0x0058bbd0
    AtFirstChild = 1;
}
inline CXMLSOMCursorTraverseChildren::~CXMLSOMCursorTraverseChildren()
{
    if (Pushed) {
        Document->CursorPop();           // 0x0058bda0
    }
}
#pragma optimize("t", on)
bool CXMLSOMDocumentBase::ValidateDataElements(CXMLSOMElementType& arg)   // 0x00590b60
{
    CXMLSOMCursorTraverseChildren scope(this);
    while (1) {
        if (!scope.Pushed) goto done;
        if (scope.AtFirstChild) {
            scope.AtFirstChild = 0;
        } else {
            bool more = CursorNextSibling();   // 0x0058bdd0
            if (!more) goto done;
        }
        CXMLSOMCursor* cur = &Cursor();            // 0x0058b510
        if (cur->Node.Node == 0) {
            void* mem = CXMLSOMNode::operator new(0x50);            // 0x00591b00
            CXMLSOMNode* obj = mem ? ::new (mem) CXMLSOMNode : 0;      // 0x0058b490
            cur->Node.Node = obj;
            obj->RefCount = 1;
        }
        CXMLSOMNode* o1 = cur->Node.Node;
        {
            CXStr local = o1->Name;
            CXMLSOMCursor* last = &Cursor();       // 0x0058b510
            if (last->Node.Node == 0) {
                void* mem = CXMLSOMNode::operator new(0x50);        // 0x00591b00
                CXMLSOMNode* obj = mem ? ::new (mem) CXMLSOMNode : 0;  // 0x0058b490
                last->Node.Node = obj;
                obj->RefCount = 1;
            }
            CXMLSOMNode* o2 = last->Node.Node;
            if (o2->Attributes.Count > 0) {   // a data element's child must have no attributes
                SetErrorMsgAtCursor(CXStr("Data error - No attributes expected on an element"));   // 0x0058e810; 0x0062b3d0
                return 0;
            }
        }
    }
done:
    return 1;
}
#pragma optimize("", on)
