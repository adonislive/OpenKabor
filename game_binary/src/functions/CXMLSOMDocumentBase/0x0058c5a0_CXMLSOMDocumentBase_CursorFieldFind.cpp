// 0x0058c5a0 CXMLSOMDocumentBase::CursorFieldFind (Mac, MMOBUGS bool CursorFieldFind(CXStr)): pushes a cursor on the node's first
// child (CursorPush 0x0058bbd0) and moves it through the siblings (CursorNextSibling 0x0058bdd0) to the first element named
// propertyName; returns whether it found one
// Source shape: CXMLSOMNodePtr::Assure 0x0058b250 inline, written as a placement new
#include "Interlocked.h"
#pragma optimize("yt", off)
#include "CXMLSOMDocumentBase.h"
#include "CXMLSOMNode.h"
#pragma optimize("t", on)
inline void* __cdecl operator new(unsigned int, void* p) { return p; }
bool CXMLSOMDocumentBase::CursorFieldFind(CXStr propertyName)   // 0x0058c5a0
{
    bool found = 0;
    if (CursorPush()) {                                         // 0x0058bbd0
        do {
            CXMLSOMCursor* cur = &Cursor();                         // 0x0058b510
            if (cur->Node.Node == 0) {
                void* p = CXMLSOMNode::operator new(0x50);      // 0x00591b00
                CXMLSOMNode* n = p ? ::new (p) CXMLSOMNode : 0;     // 0x0058b490
                cur->Node.Node = n;
                n->RefCount = 1;
            }
            CXMLSOMNode* sub = cur->Node.Node;
            if (sub->NodeType == 0) {
                CXMLSOMCursor* cur2 = &Cursor();                    // 0x0058b510
                if (cur2->Node.Node == 0) {
                    void* p = CXMLSOMNode::operator new(0x50);  // 0x00591b00
                    CXMLSOMNode* n = p ? ::new (p) CXMLSOMNode : 0; // 0x0058b490
                    cur2->Node.Node = n;
                    n->RefCount = 1;
                }
                CXMLSOMNode* node = cur2->Node.Node;
                CXStr itemName(node->Name);
                if (itemName == propertyName) {
                    found = 1;
                    break;
                }
            }
        } while (CursorNextSibling());                          // 0x0058bdd0
    }
    return found;
}
