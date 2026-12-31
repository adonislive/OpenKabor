class CXMLSOMDocument;   // the virtual document parameter (CXMLData.h)
#include "CXMLSOMDocument.h"   // the document (its SetValue 0x0058d2b0 is CXMLSOMDocumentBase's)

// 0x005b2840 CParamRGB::WriteToXMLSOM (Mac, MMOBUGS EQClasses.h:3331): writes the CParamClass part (CParamClass::WriteToXMLSOM 0x005b2660),
// then Alpha, R, G, B as document values of those names (CXMLSOMDocumentBase::SetValue 0x0058d2b0); returns true


#pragma optimize("t", on)

#include "CXStr.h"

#include "CParamRGB.h"
#include "CParamClass.h"
bool CParamRGB::WriteToXMLSOM(CXMLSOMDocument& doc)   // 0x005b2840
{
    CParamClass::WriteToXMLSOM(doc); // 0x005b2660
    doc.SetValue(CXStr("Alpha"), Alpha);  // 0x0058d2b0; 0x005fdcb4
    doc.SetValue(CXStr("R"), R); // 0x0058d2b0; 0x005fe854
    doc.SetValue(CXStr("G"), G); // 0x0058d2b0; 0x005fe840
    doc.SetValue(CXStr("B"), B); // 0x0058d2b0; 0x005fe848
    return true;
}
#pragma optimize("", on)
