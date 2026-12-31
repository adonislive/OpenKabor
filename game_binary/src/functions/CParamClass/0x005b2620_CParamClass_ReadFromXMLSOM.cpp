class CXMLSOMDocument;   // the virtual document parameter (CXMLData.h)

// 0x005b2620 CParamClass::ReadFromXMLSOM (Mac, MMOBUGS EQClasses.h:3109): reads the CXMLData part (CXMLData::ReadFromXMLSOM 0x005c1a80),
// then Item from the document's "item" value (CXMLSOMDocumentBase::GetValue 0x0058c700); returns true

#pragma optimize("gty", on)

#include "CXStr.h"

#include "CXMLSOMDocument.h"   // the document (its GetValue 0x0058c700 is CXMLSOMDocumentBase's)


#include "CParamClass.h"
bool CParamClass::ReadFromXMLSOM(CXMLSOMDocument& doc)   // 0x005b2620
{
    CXMLData::ReadFromXMLSOM(doc);   // 0x005c1a80 (the base-class member, called directly)
    doc.GetValue(CXStr("item"), Item);   // 0x0058c700; 0x0062acbc
    return true;
}
