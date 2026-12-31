class CXMLSOMDocument;   // the virtual document parameter (CXMLData.h)
#include "CParamStaticText.h"
#include "CParamStaticScreenPiece.h"

class CXMLSOMDocumentBase {   // definer's declaration (CXMLSOMDocumentBase.h; ?GetValue@CXMLSOMDocumentBase@@QAE_NVCXStr@@AA_N@Z)
public:
    bool GetValue(CXStr name, bool& value);   // 0x0058c990
};
// 0x005b9e70 CParamStaticText::ReadFromXMLSOM (Mac, MMOBUGS EQClasses.h:3536): CParamStaticScreenPiece's part (0x005b9970), then
// NoWrap, AlignCenter, AlignRight (CXMLSOMDocumentBase::GetValue 0x0058c990); returns true


#pragma optimize("t", on)

#include "CXStr.h"




bool CParamStaticText::ReadFromXMLSOM(CXMLSOMDocument& xmlDocument)   // 0x005b9e70
{
    CParamStaticScreenPiece::ReadFromXMLSOM(xmlDocument); // 0x005b9970
    ((CXMLSOMDocumentBase*)&xmlDocument)->GetValue(CXStr("NoWrap"), NoWrap);   // 0x0058c990; 0x0062bdfc
    ((CXMLSOMDocumentBase*)&xmlDocument)->GetValue(CXStr("AlignCenter"), AlignCenter);   // 0x0058c990; 0x0062bdf0
    ((CXMLSOMDocumentBase*)&xmlDocument)->GetValue(CXStr("AlignRight"), AlignRight);   // 0x0058c990; 0x0062bde4
    return true;
}
