class CXMLSOMDocument;   // the virtual document parameter (CXMLData.h)
#include "CParamStaticText.h"
#include "CXMLSOMDocumentBase.h"
#include "CParamStaticScreenPiece.h"

// 0x005b9ef0 CParamStaticText::WriteToXMLSOM (Mac, MMOBUGS EQClasses.h:3537): CParamStaticScreenPiece's part (0x005b99b0), then
// NoWrap, AlignCenter, AlignRight (CXMLSOMDocumentBase::SetValue 0x0058d370); returns true


#pragma optimize("t", on)

#include "CXStr.h"




bool CParamStaticText::WriteToXMLSOM(CXMLSOMDocument& xmlData)   // 0x005b9ef0
{
    CParamStaticScreenPiece::WriteToXMLSOM(xmlData); // 0x005b99b0
    ((CXMLSOMDocumentBase*)&xmlData)->SetValue(CXStr("NoWrap"), NoWrap); // 0x0058d370; 0x0062bdfc
    ((CXMLSOMDocumentBase*)&xmlData)->SetValue(CXStr("AlignCenter"), AlignCenter); // 0x0058d370; 0x0062bdf0
    ((CXMLSOMDocumentBase*)&xmlData)->SetValue(CXStr("AlignRight"), AlignRight); // 0x0058d370; 0x0062bde4
    return true;
}
