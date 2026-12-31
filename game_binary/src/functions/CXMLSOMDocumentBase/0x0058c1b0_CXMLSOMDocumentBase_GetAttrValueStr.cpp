// 0x0058c1b0 CXMLSOMDocumentBase::GetAttrValueStr (Mac, MMOBUGS bool GetAttrValueStr(CXStr, CXStr&)): attributeValue = the value of
// the cursor node's attribute named attributeName; returns whether it has one
#include "Interlocked.h"
#include "CXMLSOMDocumentBase.h"
#include "CXMLSOMNode.h"
#pragma optimize("t", on)
inline void* __cdecl operator new(unsigned int, void* p) { return p; }
struct XMLDocument {      // the document as these lookups use it: the cursor node (its Attributes), made on demand
    CXMLSOMNode* getColl()
    {
        CXMLSOMCursor* cur = &((CXMLSOMDocumentBase*)this)->Cursor();   // 0x0058b510
        if (cur->Node.Node == 0) {
            void* p = CXMLSOMNode::operator new(0x50);              // 0x00591b00
            CXMLSOMNode* n = p ? ::new (p) CXMLSOMNode : 0;             // 0x0058b490
            cur->Node.Node = n;
            n->RefCount = 1;
        }
        return cur->Node.Node;
    }
};
bool CXMLSOMDocumentBase::GetAttrValueStr(CXStr attributeName, CXStr& attributeValue)   // 0x0058c1b0
{
    XMLDocument* const self_ = (XMLDocument*)this;
    int index = 0;
    while (index < self_->getColl()->Attributes.Count) {
        CXMLSOMNode* c = self_->getColl();
        if (c->Attributes.Pages[index >> c->Attributes.PageShift][index & c->Attributes.PageMask].Name == attributeName) {
            CXMLSOMNode* c2 = self_->getColl();
            attributeValue = c2->Attributes.Pages[index >> c2->Attributes.PageShift][index & c2->Attributes.PageMask].Value;   // CXStr::operator=(const CXStr&) 0x00576140
            return 1;
        }
        index++;
    }
    return 0;
}
#pragma optimize("", on)
