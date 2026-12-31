class CXMLSOMDocument;   // the virtual document parameter (CXMLData.h)
#include "CXMLSOMDocument.h"   // the document (its SetValue 0x0058d2b0 is CXMLSOMDocumentBase's)

// 0x005b29e0 CParamPoint::WriteToXMLSOM (Mac, MMOBUGS EQClasses.h:3315): writes the CXMLData part
// (CXMLData::WriteToXMLSOM 0x005c1a80, ReadFromXMLSOM's code folded), then X and Y as document values of those names
// (CXMLSOMDocumentBase::SetValue 0x0058d2b0); returns true


#include "CXMLData.h"

#include "CXStr.h"

#pragma optimize("t", on)
#include "CParamPoint.h"
bool CParamPoint::WriteToXMLSOM(CXMLSOMDocument& doc)   // 0x005b29e0
{
    CXMLData::WriteToXMLSOM(doc); // 0x005c1a80
    doc.SetValue(CXStr("X"), X); // 0x0058d2b0; 0x0060db3c
    doc.SetValue(CXStr("Y"), Y); // 0x0058d2b0; 0x005fe850
    return true;
}
#pragma optimize("", on)
