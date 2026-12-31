// 0x00592430 CXMLSOMCursor::operator= -- the node assignment (CXMLSOMNodePtr::operator= inlined) and +4
#include "CXMLSOMNode.h"
#include "CXMLSOMCursor.h"

#pragma optimize("t", on)

inline CXMLSOMCursor& CXMLSOMCursor::operator=(const CXMLSOMCursor& other)   // 0x00592430 (inline: pick-any, like its callers' copies)
{
    CXMLSOMCursor* self = this;
    const CXMLSOMCursor* source = &other;
    if (self != source) {
        source->Node.Assure(); // 0x0058b250
        CXMLSOMNode* old = self->Node.Node;
        CXMLSOMNode* newObj = source->Node.Node;
        if (old != newObj) {
            if (old) {
                int refcount = old->RefCount;
                refcount--;
                old->RefCount = refcount;
                CXMLSOMNode* obj2 = self->Node.Node;
                int rc = obj2->RefCount;
                if (rc <= 0 && obj2) {
                    obj2->~CXMLSOMNode(); // 0x004023da
                    CXMLSOMNode::operator delete(obj2); // 0x00591c40
                }
            }
            CXMLSOMNode* src = source->Node.Node;
            self->Node.Node = src;
            if (src) {
                src->RefCount++;
            }
        }
    }
    self->ChildIdx = source->ChildIdx;
    return *this;
}
// Link-steering item, NOT recovered source: the pointer makes this object emit operator='s copy; nothing references it, so /OPT:REF
// drops it. This UI member's /INCLUDE key ?key@operator_assign_CXMLSOMCursor_key@@QAEAAVCXMLSOMCursor@@ABV2@@Z is no
// longer a twin function here: the de-define step aliases that name onto this object's operator= section, so
// no second copy of this code joins the fold with 0x005b3640's HTTail copy.
__declspec(selectany) CXMLSOMCursor& (CXMLSOMCursor::*CXMLSOMCursor_operator_assign_ref)(const CXMLSOMCursor&) = &CXMLSOMCursor::operator=;
#pragma optimize("", on)
