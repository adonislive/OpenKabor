// 0x0058c990 CXMLSOMDocumentBase::GetValue (Mac, MMOBUGS bool GetValue(CXStr, bool&)): outputValue = whether the named child's value
// (GetValue 0x0058c700) is "true"; returns whether it found the child
#include "CXMLSOMDocumentBase.h"
#pragma optimize("t", on)
bool CXMLSOMDocumentBase::GetValue(CXStr propertyName, bool& outputValue)   // 0x0058c990
{
    CXStr outValue;
    if (GetValue(propertyName, outValue)) {     // 0x0058c700
        outputValue = (outValue.operator==((unsigned char*)(int)"true") != 0);   // 0x005fb6d0
        return 1;
    }
    return 0;
}
#pragma optimize("", on)
