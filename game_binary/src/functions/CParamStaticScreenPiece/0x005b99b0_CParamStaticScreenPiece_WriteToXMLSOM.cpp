class CXMLSOMDocument;   // the virtual document parameter (CXMLData.h)
#include "CXMLSOMDocumentBase.h"

// 0x005b99b0 CParamStaticScreenPiece::WriteToXMLSOM (Mac, MMOBUGS EQClasses.h:3521): CParamScreenPiece's part (0x005b91e0), then
// AutoDraw (CXMLSOMDocumentBase::SetValue 0x0058d370); returns true


#pragma optimize("gty", on)

#include "CXStr.h"



#include "CParamStaticScreenPiece.h"
bool CParamStaticScreenPiece::WriteToXMLSOM(CXMLSOMDocument& initParam)   // 0x005b99b0
{
    CParamScreenPiece::WriteToXMLSOM(initParam);   // 0x005b91e0 (the base-class member, called directly)
    ((CXMLSOMDocumentBase*)&initParam)->SetValue(CXStr("AutoDraw"), AutoDraw); // 0x0058d370; 0x0062bdcc
    return true;
}
