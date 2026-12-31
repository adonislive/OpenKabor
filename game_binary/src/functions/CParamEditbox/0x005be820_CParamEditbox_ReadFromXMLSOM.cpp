class CXMLSOMDocument;   // the virtual document parameter (CXMLData.h)
#include "CParamEditbox.h"
#include "CParamControl.h"

#include "CXMLSOMDocument.h"   // the document (its GetValue 0x0058c990 is CXMLSOMDocumentBase's)
// 0x005be820 CParamEditbox::ReadFromXMLSOM (Mac, MMOBUGS EQClasses.h:3157): reads the CParamControl part
// (CParamControl::ReadFromXMLSOM 0x005bad10), then Style_Multiline (CXMLSOMDocumentBase::GetValue 0x0058c990); returns true


#pragma optimize("t", on)

#include "CXStr.h"

bool CParamEditbox::ReadFromXMLSOM(CXMLSOMDocument& doc)   // 0x005be820
{
    CParamControl::ReadFromXMLSOM(doc); // 0x005bad10
    doc.GetValue(CXStr("Style_Multiline"), Style_Multiline);   // 0x0058c990; 0x0062bfbc
    return true;
}
