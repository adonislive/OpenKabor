class CXMLSOMDocument;   // the virtual document parameter (CXMLData.h)

// 0x005b2990 CParamPoint::ReadFromXMLSOM (Mac, MMOBUGS EQClasses.h:3314): reads the CXMLData part (CXMLData::ReadFromXMLSOM 0x005c1a80),
// then X and Y from the document's values of those names (CXMLSOMDocumentBase::GetValue 0x0058c8a0); returns true


#include "CXMLData.h"

#include "CXStr.h"

#include "CXMLSOMDocument.h"   // the document (its GetValue 0x0058c8a0 is CXMLSOMDocumentBase's)


#pragma optimize("t", on)
#include "CParamPoint.h"
bool CParamPoint::ReadFromXMLSOM(CXMLSOMDocument& doc)   // 0x005b2990
{
    CXMLData::ReadFromXMLSOM(doc); // 0x005c1a80
    doc.GetValue(CXStr("X"), X);   // 0x0058c8a0; 0x0060db3c
    doc.GetValue(CXStr("Y"), Y);   // 0x0058c8a0; 0x005fe850
    return true;
}
#pragma optimize("", on)
