// 0x0058ca90 CXMLSOMDocumentBase::FieldParseClassItem (Mac, MMOBUGS bool FieldParseClassItem(CXStr, CXStr&, CXStr&)): splits
// "class:item" at the colon (CXStr::Find 0x00578250, Copy 0x00577a60) into its two parts; returns whether there was a colon
#include "CXMLSOMDocumentBase.h"
#pragma optimize("t", on)
bool CXMLSOMDocumentBase::FieldParseClassItem(CXStr inputString, CXStr& outPath, CXStr& outKey)   // 0x0058ca90
{
    int colonPos;
    if (((CXStr*)(&inputString))->Find(':', colonPos)) {   // 0x00578250
        ((CXStr*)(&outPath))->operator=(((CXStr*)(&inputString))->Copy(0, colonPos)); // 0x00576140 ; 0x00577a60
        ((CXStr*)(&outKey))->operator=(((CXStr*)(&inputString))->Copy(colonPos + 1, 0xffff)); // 0x00576140 ; 0x00577a60
        return 1;
    }
    return 0;
}
#pragma optimize("", on)
