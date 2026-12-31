class CXMLSOMDocument;   // the virtual document parameter (CXMLData.h)
#include "CParamStaticAnimation.h"
#include "CParamStaticScreenPiece.h"

class CXMLSOMDocument {   // definer's declaration (CXMLSOMDocument.h; ?GetValueObjectId@CXMLSOMDocument@@QAE_NVCXStr@@0AAI@Z)
public:
    bool GetValueObjectId(CXStr cls, CXStr name, unsigned int& id);   // 0x005c4ff0
};
// 0x005b9a90 CParamStaticAnimation::ReadFromXMLSOM (Mac, MMOBUGS EQClasses.h:3473): CParamStaticScreenPiece's part (0x005b9970),
// then Animation, a Ui2DAnimation object id (CXMLSOMDocument::GetValueObjectId 0x005c4ff0); returns true


#pragma optimize("t", on)

#include "CXStr.h"


bool CParamStaticAnimation::ReadFromXMLSOM(CXMLSOMDocument& xmlDocument)   // 0x005b9a90
{
    CParamStaticScreenPiece::ReadFromXMLSOM(xmlDocument); // 0x005b9970
    xmlDocument.GetValueObjectId(CXStr("Animation"), CXStr("Ui2DAnimation"), *(unsigned int*)&Animation);   // 0x005c4ff0; 0x0062bdd8; 0x0062ba4c
    return true;
}
