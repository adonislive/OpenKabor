class CXMLSOMDocument;   // the virtual document parameter (CXMLData.h)

// 0x005b2ae0 CParamSize::ReadFromXMLSOM (Mac, MMOBUGS EQClasses.h:3393): reads the CXMLData part (CXMLData::ReadFromXMLSOM 0x005c1a80),
// then CX and CY from the document's values of those names (CXMLSOMDocumentBase::GetValue 0x0058c8a0); returns true


#include "CXMLData.h"

#include "CXStr.h"

#include "CXMLSOMDocument.h"   // the document (its GetValue 0x0058c8a0 is CXMLSOMDocumentBase's)


#pragma optimize("t", on)
#include "CParamSize.h"
bool CParamSize::ReadFromXMLSOM(CXMLSOMDocument& doc)   // 0x005b2ae0
{
    CXMLData::ReadFromXMLSOM(doc); // 0x005c1a80
    doc.GetValue(CXStr("CX"), CX);   // 0x0058c8a0; 0x0062ba88
    doc.GetValue(CXStr("CY"), CY);   // 0x0058c8a0; 0x0062ba84
    return true;
}
#pragma optimize("", on)
