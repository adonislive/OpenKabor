// 0x0058c8a0 CXMLSOMDocumentBase::GetValue (Mac, MMOBUGS bool GetValue(CXStr, int&)): outputValue = the named child's value (GetValue
// 0x0058c700) as an int (CXStr::ConvertToInt 0x00577fe0); returns whether it found the child
#include "CXMLSOMDocumentBase.h"
#pragma optimize("t", on)
bool CXMLSOMDocumentBase::GetValue(CXStr propertyName, int& outputValue)   // 0x0058c8a0
{
    CXStr outValue;
    if (GetValue(propertyName, outValue)) {     // 0x0058c700
        outputValue = outValue.ConvertToInt();  // 0x00577fe0
        return 1;
    }
    return 0;
}
#pragma optimize("", on)
