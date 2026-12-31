// 0x005925c0 ArrayClass2<CXMLSOMElement>::SetElementIdx -- stores a copy of the element (its operator= inline here)
#include "CXStr.h"
#include "CXMLSOMElement.h"
#include "ArrayClass2.h"


#pragma optimize("t", on)
template<> void ArrayClass2<CXMLSOMElement>::SetElementIdx(int index, const CXMLSOMElement& element_r)   // 0x005925c0
{
    const CXMLSOMElement* element = (const CXMLSOMElement*)&element_r;
    if (index < 0) return;
    if (index >= this->Count) {
        int newSize = index + 1;
        Assure(newSize);                            // 0x005932e0
        if (this->Valid) {
            this->Count = newSize;
        }
    }
    if (!this->Valid) return;
    CXMLSOMElement* dst = (CXMLSOMElement*)this->Pages[index >> this->PageShift] + (this->PageMask & index);
    dst->Name = element->Name;
    dst->Type = element->Type;
    dst->TypeClass = element->TypeClass;
    dst->TypeItem = element->TypeItem;
    dst->MinOccurs = element->MinOccurs;
    dst->MaxOccurs = element->MaxOccurs;
    dst->DefaultValue = element->DefaultValue;
    dst->IsInternal = element->IsInternal;
    dst->Unknown1D = element->Unknown1D;
    dst->Unknown1E = element->Unknown1E;
    dst->Unknown20 = element->Unknown20;
    dst->Unknown24 = element->Unknown24;
    dst->Unknown28 = element->Unknown28;
}
#pragma optimize("", on)
