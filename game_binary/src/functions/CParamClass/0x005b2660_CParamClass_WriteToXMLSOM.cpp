class CXMLSOMDocument;   // the virtual document parameter (CXMLData.h)

// 0x005b2660 CParamClass::WriteToXMLSOM (Mac, MMOBUGS EQClasses.h:3110): writes the CXMLData part and nothing of its own (Item is not
// written): it calls CXMLData::WriteToXMLSOM 0x005c1a80 (the same code as CXMLData::ReadFromXMLSOM, folded); returns true
#pragma optimize("t", on)
#include "CParamClass.h"
bool CParamClass::WriteToXMLSOM(CXMLSOMDocument& doc)   // 0x005b2660
{
    CXMLData::WriteToXMLSOM(doc);   // 0x005c1a80
    return true;
}
#pragma optimize("", on)
