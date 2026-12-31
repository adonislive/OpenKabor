// 0x0058b990 CXMLSOMNodePtr::operator= (Mac, MMOBUGS operator=(const CXMLSOMNodePtr&)): makes sure other holds a node (Assure
// 0x0058b250), releases the old node (deleted when its count reaches 0), takes the other one and counts it
#include "CXMLSOMNode.h"

#pragma optimize("t", on)

CXMLSOMNodePtr& CXMLSOMNodePtr::operator=(const CXMLSOMNodePtr& other)   // 0x0058b990
{
    CXMLSOMNodePtr* self = this;
    const CXMLSOMNodePtr* source = &other;
    if (self != source) {
        source->Assure(); // 0x0058b250
        CXMLSOMNode* old = self->Node;
        CXMLSOMNode* newObj = source->Node;
        if (old != newObj) {
            if (old) {
                int refcount = old->RefCount;
                refcount--;
                old->RefCount = refcount;
                CXMLSOMNode* obj2 = self->Node;
                int rc = obj2->RefCount;
                if (rc <= 0 && obj2) {
                    obj2->~CXMLSOMNode(); // 0x004023da
                    CXMLSOMNode::operator delete(obj2); // 0x00591c40
                }
            }
            CXMLSOMNode* src = source->Node;
            self->Node = src;
            if (src) {
                src->RefCount++;
            }
        }
    }
    return *this;
}
#pragma optimize("", on)
