// 0x00592880 ArrayClass2<CXMLSOMNodePtr>::SetElementIdx -- stores the node pointer (its operator= inline here)
#pragma optimize("t", on)
#include "CXMLSOMNode.h"
#include "ArrayClass2.h"

template<> void ArrayClass2<CXMLSOMNodePtr>::SetElementIdx(int index, const CXMLSOMNodePtr& element)   // 0x00592880
{
    const CXMLSOMNodePtr* newItemPtr = &element;
    if (index >= 0) {
        if (index >= this->Count) {
            int newCap = index + 1;
            Assure(newCap);                         // 0x00591dd0
            if (!this->Valid)
                return;
            this->Count = newCap;
        }
        if (this->Valid) {
            int pageIndex = index >> this->PageShift;
            int slotIndex = this->PageMask & index;
            CXMLSOMNodePtr* slot = &this->Pages[pageIndex][slotIndex];
            if (slot != newItemPtr) {
                newItemPtr->Assure();   // 0x0058b250
                CXMLSOMNode* old = slot->Node;
                CXMLSOMNode* newObj = newItemPtr->Node;
                if (old != newObj) {
                    if (old) {
                        int refcount = old->RefCount;
                        refcount--;
                        old->RefCount = refcount;
                        CXMLSOMNode* obj2 = slot->Node;
                        int rc = obj2->RefCount;
                        if (rc <= 0 && obj2) {
                            obj2->~CXMLSOMNode();                      // 0x004023da
                            CXMLSOMNode::operator delete((void*)obj2); // 0x00591c40
                        }
                    }
                    CXMLSOMNode* src = newItemPtr->Node;
                    slot->Node = src;
                    if (src) {
                        src->RefCount++;
                    }
                }
            }
        }
    }
}
#pragma optimize("", on)
