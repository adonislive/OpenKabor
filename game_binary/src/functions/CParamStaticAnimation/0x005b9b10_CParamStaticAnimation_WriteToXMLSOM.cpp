class CXMLSOMDocument;   // the virtual document parameter (CXMLData.h)
#include "CParamStaticAnimation.h"
#include "CParamStaticScreenPiece.h"

class CXMLSOMDocument {   // the definer's class (CXMLSOMDocument.h: ?SetValueObjectId@CXMLSOMDocument@@QAE_NVCXStr@@0I@Z, 0x005c5430; declared here with only the member this file needs)
public:
    bool SetValueObjectId(CXStr cls, CXStr name, unsigned int id);
};
// 0x005b9b10 CParamStaticAnimation::WriteToXMLSOM (Mac, MMOBUGS EQClasses.h:3474): CParamStaticScreenPiece's part (0x005b99b0),
// then Animation as a Ui2DAnimation object id (CXMLSOMDocument::SetValueObjectId 0x005c5430); returns true


#pragma optimize("t", on)

#include "CXStr.h"



bool CParamStaticAnimation::WriteToXMLSOM(CXMLSOMDocument& xmlData)   // 0x005b9b10
{
    CParamStaticScreenPiece::WriteToXMLSOM(xmlData); // 0x005b99b0
    xmlData.SetValueObjectId(CXStr("Animation"), CXStr("Ui2DAnimation"), Animation); // 0x005c5430; 0x0062bdd8; 0x0062ba4c
    return true;
}
