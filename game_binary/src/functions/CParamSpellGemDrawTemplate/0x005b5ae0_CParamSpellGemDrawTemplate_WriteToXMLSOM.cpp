class CXMLSOMDocument;   // the virtual document parameter (CXMLData.h)
#include "CParamSpellGemDrawTemplate.h"
#include "CParamClass.h"

class CXMLSOMDocument {   // the definer's class (CXMLSOMDocument.h: ?SetValueObjectId@CXMLSOMDocument@@QAE_NVCXStr@@0I@Z, 0x005c5430; declared here with only the member this file needs)
public:
    bool SetValueObjectId(CXStr cls, CXStr name, unsigned int id);
};
// 0x005b5ae0 CParamSpellGemDrawTemplate::WriteToXMLSOM (Mac, MMOBUGS EQClasses.h:3458): CParamClass's part (0x005b2660), then the
// three animation ids, each as a Ui2DAnimation object id (CXMLSOMDocument::SetValueObjectId 0x005c5430); returns true


#pragma optimize("t", on)

#include "CXStr.h"



bool CParamSpellGemDrawTemplate::WriteToXMLSOM(CXMLSOMDocument& xmlData)   // 0x005b5ae0
{
    CParamClass::WriteToXMLSOM(xmlData); // 0x005b2660
    xmlData.SetValueObjectId(CXStr("Holder"), CXStr("Ui2DAnimation"), Holder); // 0x005c5430; 0x0062bbb8; 0x0062ba4c
    xmlData.SetValueObjectId(CXStr("Background"), CXStr("Ui2DAnimation"), Background); // 0x005c5430; 0x0062bba0; 0x0062ba4c
    xmlData.SetValueObjectId(CXStr("Highlight"), CXStr("Ui2DAnimation"), Highlight); // 0x005c5430; 0x0062bbac; 0x0062ba4c
    return true;
}
