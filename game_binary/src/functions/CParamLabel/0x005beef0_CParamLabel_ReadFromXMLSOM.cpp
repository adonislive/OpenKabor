class CXMLSOMDocument;   // the virtual document parameter (CXMLData.h)
#include "CParamLabel.h"
#include "CParamControl.h"

#include "CXMLSOMDocument.h"
// 0x005beef0 CParamLabel::ReadFromXMLSOM (Mac, MMOBUGS EQClasses.h:3251): CParamControl's part (0x005bad10), EQType
// (CXMLSOMDocumentBase::GetValue 0x0058c8a0), NoWrap, AlignCenter, AlignRight (GetValue 0x0058c990); returns true


#pragma optimize("t", on)

#include "CXStr.h"



bool CParamLabel::ReadFromXMLSOM(CXMLSOMDocument& xmlDocument)   // 0x005beef0
{
    CParamControl::ReadFromXMLSOM(xmlDocument); // 0x005bad10
    xmlDocument.GetValue(CXStr("EQType"), EQType);   // 0x0058c8a0; 0x0062bf74
    xmlDocument.GetValue(CXStr("NoWrap"), NoWrap);   // 0x0058c990; 0x0062bdfc
    xmlDocument.GetValue(CXStr("AlignCenter"), AlignCenter);   // 0x0058c990; 0x0062bdf0
    xmlDocument.GetValue(CXStr("AlignRight"), AlignRight);   // 0x0058c990; 0x0062bde4
    return true;
}
