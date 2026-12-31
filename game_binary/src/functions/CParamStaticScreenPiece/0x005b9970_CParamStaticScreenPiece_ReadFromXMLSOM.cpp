class CXMLSOMDocument;   // the virtual document parameter (CXMLData.h)
// 0x005b9970 CParamStaticScreenPiece::ReadFromXMLSOM (Mac, MMOBUGS EQClasses.h:3520): CParamScreenPiece's part (0x005b8ae0), then
// AutoDraw (CXMLSOMDocumentBase::GetValue 0x0058c990); returns true

#pragma optimize("t", on)

#include "CXStr.h"


#include "CParamStaticScreenPiece.h"
class CXMLSOMDocumentBase {   // definer's declaration (CXMLSOMDocumentBase.h; ?GetValue@CXMLSOMDocumentBase@@QAE_NVCXStr@@AA_N@Z)
public:
    bool GetValue(CXStr name, bool& value);   // 0x0058c990
};
bool CParamStaticScreenPiece::ReadFromXMLSOM(CXMLSOMDocument& xmlDocument)   // 0x005b9970
{
    CParamScreenPiece::ReadFromXMLSOM(xmlDocument);   // 0x005b8ae0 (the base-class member, called directly)
    ((CXMLSOMDocumentBase*)&xmlDocument)->GetValue(CXStr("AutoDraw"), AutoDraw);   // 0x0058c990; 0x0062bdcc
    return true;
}
