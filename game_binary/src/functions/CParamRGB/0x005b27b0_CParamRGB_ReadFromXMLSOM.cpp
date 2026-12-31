class CXMLSOMDocument;   // the virtual document parameter (CXMLData.h)

// 0x005b27b0 CParamRGB::ReadFromXMLSOM (Mac, MMOBUGS EQClasses.h:3330): reads the CParamClass part (CParamClass::ReadFromXMLSOM 0x005b2620),
// then Alpha, R, G, B from the document's values of those names (CXMLSOMDocumentBase::GetValue 0x0058c8a0); returns true


#pragma optimize("t", on)

#include "CXStr.h"

#include "CXMLSOMDocument.h"   // the document (its GetValue 0x0058c8a0 is CXMLSOMDocumentBase's)

#include "CParamRGB.h"
#include "CParamClass.h"
bool CParamRGB::ReadFromXMLSOM(CXMLSOMDocument& doc)   // 0x005b27b0
{
    CParamClass::ReadFromXMLSOM(doc); // 0x005b2620
    doc.GetValue(CXStr("Alpha"), Alpha);  // 0x0058c8a0; string 0x005fdcb4
    doc.GetValue(CXStr("R"), R);   // 0x0058c8a0; 0x005fe854
    doc.GetValue(CXStr("G"), G);   // 0x0058c8a0; 0x005fe840
    doc.GetValue(CXStr("B"), B);   // 0x0058c8a0; 0x005fe848
    return true;
}
#pragma optimize("", on)
