// 0x00590b20 CXMLSOMDocumentBase::ValidateSchema -- the four schema / data validators
#include "CXMLSOMDocumentBase.h"
#pragma optimize("t", on)
bool CXMLSOMDocumentBase::ValidateSchema()   // 0x00590b20
{
    if (ValidateSchemaDefinition() && ValidateSchemaCategories() && ValidateSchemaTypeRefs() && ValidateData())   // 0x00590030 ; 0x00590370 ; 0x00590700 ; 0x00590ce0
        return 1;
    return 0;
}
#pragma optimize("", on)
