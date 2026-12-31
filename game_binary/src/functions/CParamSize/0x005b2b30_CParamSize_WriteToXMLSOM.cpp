class CXMLSOMDocument;   // the virtual document parameter (CXMLData.h)
#include "CXMLSOMDocument.h"   // the document (its SetValue 0x0058d2b0 is CXMLSOMDocumentBase's)

// 0x005b2b30 CParamSize::WriteToXMLSOM (Mac, MMOBUGS EQClasses.h:3394): writes the CXMLData part
// (CXMLData::WriteToXMLSOM 0x005c1a80, ReadFromXMLSOM's code folded), then CX and CY as document values of those names
// (CXMLSOMDocumentBase::SetValue 0x0058d2b0); returns true


#include "CXMLData.h"

#include "CXStr.h"

#pragma optimize("t", on)
#include "CParamSize.h"
bool CParamSize::WriteToXMLSOM(CXMLSOMDocument& doc)   // 0x005b2b30
{
    CXMLData::WriteToXMLSOM(doc); // 0x005c1a80
    doc.SetValue(CXStr("CX"), CX); // 0x0058d2b0; 0x0062ba88
    doc.SetValue(CXStr("CY"), CY); // 0x0058d2b0; 0x0062ba84
    return true;
}
#pragma optimize("", on)
