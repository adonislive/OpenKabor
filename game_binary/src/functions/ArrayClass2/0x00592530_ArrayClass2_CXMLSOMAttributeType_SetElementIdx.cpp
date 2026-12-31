// 0x00592530 ArrayClass2<CXMLSOMAttributeType>::SetElementIdx -- stores a copy of the element (its operator= inline here:
// the five CXStr members)
// member function, 2 stack args
// The same shape as 0x00592880 ArrayClass2<CXMLSOMNodePtr>::SetElementIdx

#pragma optimize("t", on)

#include "CXStr.h"
#include "CXMLSOMAttributeType.h"
#include "ArrayClass2.h"

template<> void ArrayClass2<CXMLSOMAttributeType>::SetElementIdx(int elementIndex, const CXMLSOMAttributeType& element)   // 0x00592530
{
    const CXMLSOMAttributeType* sourceElementPtr = &element;
    if (elementIndex >= 0) {
        if (elementIndex >= Count) {
            int newCap = elementIndex + 1;
            Assure(newCap);                         // 0x00593130
            if (Valid)
                Count = newCap;
        }
        if (Valid) {
            int pageIdx = elementIndex >> PageShift;
            int slotIdx = PageMask & elementIndex;
            CXMLSOMAttributeType* slot = &Pages[pageIdx][slotIdx];
            slot->Name = sourceElementPtr->Name;  // 0x00576140
            slot->Type = sourceElementPtr->Type;  // 0x00576140
            slot->Unknown08 = sourceElementPtr->Unknown08;  // 0x00576140
            slot->Unknown0C = sourceElementPtr->Unknown0C;  // 0x00576140
            slot->Unknown10 = sourceElementPtr->Unknown10;  // 0x00576140
        }
    }
}
