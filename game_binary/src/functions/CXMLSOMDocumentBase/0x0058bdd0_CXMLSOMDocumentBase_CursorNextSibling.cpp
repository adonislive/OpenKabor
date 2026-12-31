// 0x0058bdd0 CXMLSOMDocumentBase::CursorNextSibling (Mac, MMOBUGS bool CursorNextSibling()): when the cursor's parent has a child
// after it, moves the cursor to that child and returns 1; else 0
#pragma optimize("", on)
#pragma optimize("t", on)
#include "CXMLSOMDocumentBase.h"
#include "CXMLSOMNode.h"
bool CXMLSOMDocumentBase::CursorNextSibling()   // 0x0058bdd0
{
    CXMLSOMCursor* currentItem = &Cursor();                       // 0x0058b510
    if (CursorStack.Count <= 1) return 0;
    CXMLSOMNodePtr* parentCollection = &CursorParent().Node;      // 0x0058b530
    parentCollection->Assure();                                   // 0x0058b250
    if (currentItem->ChildIdx >= parentCollection->Node->Children.Count - 1) return 0;
    currentItem->ChildIdx = currentItem->ChildIdx + 1;
    parentCollection->Assure();                                   // 0x0058b250
    CXMLSOMNode* pn = parentCollection->Node;
    ArrayClass2<CXMLSOMNodePtr>* t = &pn->Children;
    CXMLSOMNodePtr* page = t->Pages[currentItem->ChildIdx >> t->PageShift];
    parentCollection = &page[t->PageMask & currentItem->ChildIdx];
    if (&currentItem->Node != parentCollection) {
        parentCollection->Assure();                               // 0x0058b250
        CXMLSOMNode* old = currentItem->Node.Node;
        if (old != parentCollection->Node) {
            if (old != 0) {
                old->RefCount = old->RefCount - 1;
                old = currentItem->Node.Node;
                if (old->RefCount <= 0 && old != 0) {
                    old->~CXMLSOMNode();                          // 0x004023da
                    CXMLSOMNode::operator delete(old);            // 0x00591c40
                }
            }
            old = parentCollection->Node;
            currentItem->Node.Node = old;
            if (old != 0) {
                old->RefCount = old->RefCount + 1;
            }
        }
    }
    return 1;
}
#pragma optimize("", on)
