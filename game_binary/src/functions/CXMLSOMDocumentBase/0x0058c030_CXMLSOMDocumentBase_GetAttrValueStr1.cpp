// 0x0058c030 CXMLSOMDocumentBase::GetAttrValueStr (Mac, MMOBUGS CXStr GetAttrValueStr(CXStr)): the value of the cursor node's
// attribute named attributeName, or an empty string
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
CXStr CXMLSOMDocumentBase::GetAttrValueStr(CXStr attributeName)   // 0x0058c030
{
    XMLDocument* const self_ = (XMLDocument*)this;
    int index = 0;
    while (index < self_->getColl()->Attributes.Count) {
        CXMLSOMNode* c = self_->getColl();
        if (c->Attributes.Pages[index >> c->Attributes.PageShift][index & c->Attributes.PageMask].Name == attributeName) {
            CXMLSOMNode* c2 = self_->getColl();
            return c2->Attributes.Pages[index >> c2->Attributes.PageShift][index & c2->Attributes.PageMask].Value;
        }
        index++;
    }
    return CXStr();
}
#pragma optimize("", on)
