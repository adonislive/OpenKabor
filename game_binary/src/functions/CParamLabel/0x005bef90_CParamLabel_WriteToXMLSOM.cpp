class CXMLSOMDocument;   // the virtual document parameter (CXMLData.h)
#include "CParamLabel.h"
#include "CXMLSOMDocument.h"
#include "CParamControl.h"

// 0x005bef90 CParamLabel::WriteToXMLSOM (Mac, MMOBUGS EQClasses.h:3252): CParamControl's part (0x005bae30), EQType
// (CXMLSOMDocumentBase::SetValue 0x0058d2b0), NoWrap, AlignCenter, AlignRight (SetValue 0x0058d370); returns true


#pragma optimize("t", on)

#include "CXStr.h"



bool CParamLabel::WriteToXMLSOM(CXMLSOMDocument& xmlDocument)   // 0x005bef90
{
    CParamControl::WriteToXMLSOM(xmlDocument); // 0x005bae30
    xmlDocument.SetValue(CXStr("EQType"), EQType); // 0x0058d2b0; 0x0062bf74
    xmlDocument.SetValue(CXStr("NoWrap"), NoWrap); // 0x0058d370; 0x0062bdfc
    xmlDocument.SetValue(CXStr("AlignCenter"), AlignCenter); // 0x0058d370; 0x0062bdf0
    xmlDocument.SetValue(CXStr("AlignRight"), AlignRight); // 0x0058d370; 0x0062bde4
    return true;
}
