#include "CXStr.h"
// 0x0058c320 CXMLSOMDocumentBase::GetAttrValueInt (Mac, MMOBUGS bool GetAttrValueInt(CXStr, int&)): outValue = atoi 0x005c67f6 of the value of
// the cursor node's attribute named attributeName; returns whether it has one
#include <stdlib.h>  // atoi (the real C runtime header)
#include "CXMLSOMDocumentBase.h"
#include "CXMLSOMNode.h"
inline void* __cdecl operator new(unsigned int, void* p) { return p; }
inline CXMLSOMAttribute& AttrAt(CXMLSOMNode* n, int i) { return n->Attributes.Pages[i >> n->Attributes.PageShift][i & n->Attributes.PageMask]; }   // the attribute i
struct XMLDoc_c320 {
    CXMLSOMNode* getMap() {   // the cursor node, made on demand
        CXMLSOMCursor* slot = &((CXMLSOMDocumentBase*)this)->Cursor();   // 0x0058b510
        if (slot->Node.Node == 0) {
            CXMLSOMNode* p = (CXMLSOMNode*)CXMLSOMNode::operator new(0x50);           // 0x00591b00
            p = p ? ::new ((void*)p) CXMLSOMNode : 0;                                  // 0x0058b490
            slot->Node.Node = p;
            p->RefCount = 1;
        }
        return slot->Node.Node;
    }
};
extern "C" void g_ctx_pad_CXMLSOMDocumentBase_GetAttrValueInt(void) { }   // 0x0058c320; the same original pad, named per file (as 0x00579dc0's g_ctx_pad_sit): one shared name _g_ctx_pad would be defined in 32 objects (a link duplicate)
#pragma optimize("t", on)
bool CXMLSOMDocumentBase::GetAttrValueInt(CXStr attributeName, int& outValue)   // 0x0058c320
{
    XMLDoc_c320* const self_ = (XMLDoc_c320*)this;
    for (int i = 0; i < self_->getMap()->Attributes.Count; i++) {
        if (AttrAt(self_->getMap(), i).Name.operator==(attributeName)) { // 0x00576a70
            outValue = atoi(AttrAt(self_->getMap(), i).Value.operator char*());  // 0x005c67f6; 0x00577e80
            return 1;
        }
    }
    return 0;
}
#pragma optimize("", on)
