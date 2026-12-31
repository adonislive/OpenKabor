
// ArrayClass2<CXMLDataPtr>::SetElementIdx (0x005ab450) -- grows the array to hold the index if needed (Assure 0x005aac10) and assigns
// the data pointer there (CXMLDataPtr::operator= 0x005aa090, inline here); nothing for an index below 0
// (the template's member: PPC SetElementIdx on ArrayClass2<CXMLSOMNodePtr> 0x00592880 and other instances; an explicit specialization)
#pragma optimize("t", on)
#include "CXMLDataPtr.h"
#include "CXMLData.h"
#include "ArrayClass2.h"


template<> void ArrayClass2<CXMLDataPtr>::SetElementIdx(int index, const CXMLDataPtr& element)   // 0x005ab450
{
    const CXMLDataPtr* newItemData = &element;
    if (index >= 0) {
        if (index >= this->Count) {
            int newCap = index + 1;
            Assure(newCap);                                 // 0x005aac10
            if (this->Valid) {
                this->Count = newCap;
            }
        }
        if (this->Valid) {
            int pageIdx = index >> this->PageShift;
            int slotIdx = this->PageMask & index;
            CXMLDataPtr* slot = &this->Pages[pageIdx][slotIdx];
            if (slot != newItemData) {
                CXMLData* refObj = slot->Data;
                if (refObj) {
                    refObj->RefCount--;
                    CXMLData* obj2 = slot->Data;
                    if (obj2->RefCount == 0) {
                        delete obj2;
                        slot->Data = 0;
                    }
                }
                slot->IsLeaf = newItemData->IsLeaf;
                CXMLData* newRef = newItemData->Data;
                slot->Data = newRef;
                if (newRef) {
                    newRef->RefCount++;
                }
            }
        }
    }
}
#pragma optimize("", on)
