class CXMLSOMDocument;   // the virtual document parameter (CXMLData.h)
#include "CParamSpellGemDrawTemplate.h"
#include "CParamClass.h"

class CXMLSOMDocument {   // definer's declaration (CXMLSOMDocument.h; ?GetValueObjectId@CXMLSOMDocument@@QAE_NVCXStr@@0AAI@Z)
public:
    bool GetValueObjectId(CXStr cls, CXStr name, unsigned int& id);   // 0x005c4ff0
};
// 0x005b59f0 CParamSpellGemDrawTemplate::ReadFromXMLSOM (Mac, MMOBUGS EQClasses.h:3457): CParamClass's part (0x005b2620), then the
// three animation ids, each a Ui2DAnimation object id (CXMLSOMDocument::GetValueObjectId 0x005c4ff0); returns true


#pragma optimize("t", on)

#include "CXStr.h"



bool CParamSpellGemDrawTemplate::ReadFromXMLSOM(CXMLSOMDocument& xmlDocument)   // 0x005b59f0
{
    CParamClass::ReadFromXMLSOM(xmlDocument); // 0x005b2620
    xmlDocument.GetValueObjectId(CXStr("Holder"), CXStr("Ui2DAnimation"), *(unsigned int*)(&Holder));   // 0x005c4ff0; 0x0062bbb8; 0x0062ba4c
    xmlDocument.GetValueObjectId(CXStr("Background"), CXStr("Ui2DAnimation"), *(unsigned int*)(&Background));   // 0x005c4ff0; 0x0062bba0; 0x0062ba4c
    xmlDocument.GetValueObjectId(CXStr("Highlight"), CXStr("Ui2DAnimation"), *(unsigned int*)(&Highlight));   // 0x005c4ff0; 0x0062bbac; 0x0062ba4c
    return true;
}
