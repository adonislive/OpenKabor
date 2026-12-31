class CXMLSOMDocument;   // the virtual document parameter (CXMLData.h)
#include "CParamEditbox.h"
#include "CXMLSOMDocument.h"   // the document (its SetValue 0x0058d370 is CXMLSOMDocumentBase's)
#include "CParamControl.h"

// 0x005be860 CParamEditbox::WriteToXMLSOM (Mac, MMOBUGS EQClasses.h:3158): writes the CParamControl part
// (CParamControl::WriteToXMLSOM 0x005bae30), then Style_Multiline (CXMLSOMDocumentBase::SetValue 0x0058d370); returns true


#pragma optimize("t", on)

#include "CXStr.h"

bool CParamEditbox::WriteToXMLSOM(CXMLSOMDocument& doc)   // 0x005be860
{
    CParamControl::WriteToXMLSOM(doc); // 0x005bae30
    doc.SetValue(CXStr("Style_Multiline"), Style_Multiline); // 0x0058d370; 0x0062bfbc
    return true;
}
#pragma optimize("", on)
