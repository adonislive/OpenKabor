// 0x005c4ff0 CXMLSOMDocument::GetValueObjectId(CXStr, CXStr, unsigned int&) (Mac, MMOBUGS EQClasses.h:4884): reads the value
// (CXMLSOMDocumentBase::GetValue 0x0058c700), then its object id in the class (FieldParseItemOfClass 0x005c5ae0)
#include "CXMLSOMDocument.h"
#pragma optimize("t", on)

bool CXMLSOMDocument::GetValueObjectId(CXStr propertyName, CXStr schemaPath, unsigned int& output)   // 0x005c4ff0
{
    CXStr outValue;
    if (GetValue(propertyName, outValue)) {                           // 0x0058c700
        output = 0;
        return FieldParseItemOfClass(outValue, schemaPath, output);   // 0x005c5ae0
    }
    return 0;
}
