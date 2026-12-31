// 0x00593470 CXMLSOMElement::CXMLSOMElement (MMOBUGS CXMLSOMElement()): its strings empty, MinOccurs / MaxOccurs -1, IsInternal and
// the two flag bytes after it 0
#pragma optimize("t", on)
#include "CXMLSOMElement.h"

CXMLSOMElement::CXMLSOMElement()   // 0x00593470
{
    MinOccurs = -1;
    MaxOccurs = -1;
    IsInternal = 0;
    Unknown1D = 0;
    Unknown1E = 0;
}
#pragma optimize("", on)
