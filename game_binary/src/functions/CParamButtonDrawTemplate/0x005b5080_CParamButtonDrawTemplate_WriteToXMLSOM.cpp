class CXMLSOMDocument;   // the virtual document parameter (CXMLData.h)
#include "CXStr.h"   // first, before any optimize pragma: CXStr's out-of-line ~CXStr / copy ctor take the binary's /Os forms (CXStr checklist item 15)

// 0x005b5080 CParamButtonDrawTemplate::WriteToXMLSOM (Mac, MMOBUGS EQClasses.h:3094): CParamClass's part (0x005b2660), then the ten
// animation ids, each as a Ui2DAnimation object id (CXMLSOMDocument::SetValueObjectId 0x005c5430); returns true


#pragma optimize("t", on)




#include "CParamButtonDrawTemplate.h"
#include "CParamClass.h"
class CXMLSOMDocument {   // the definer's class (CXMLSOMDocument.h: ?SetValueObjectId@CXMLSOMDocument@@QAE_NVCXStr@@0I@Z, 0x005c5430; declared here with only the member this file needs)
public:
    bool SetValueObjectId(CXStr cls, CXStr name, unsigned int id);
};
bool CParamButtonDrawTemplate::WriteToXMLSOM(CXMLSOMDocument& xmlData)   // 0x005b5080
{
    CParamClass::WriteToXMLSOM(xmlData); // 0x005b2660
    xmlData.SetValueObjectId(CXStr("Normal"), CXStr("Ui2DAnimation"), Normal); // 0x005c5430; 0x0062bb64; 0x0062ba4c
    xmlData.SetValueObjectId(CXStr("Pressed"), CXStr("Ui2DAnimation"), Pressed); // 0x005c5430; 0x0062bb5c; 0x0062ba4c
    xmlData.SetValueObjectId(CXStr("Flyby"), CXStr("Ui2DAnimation"), Flyby); // 0x005c5430; 0x0062bb54; 0x0062ba4c
    xmlData.SetValueObjectId(CXStr("Disabled"), CXStr("Ui2DAnimation"), Disabled); // 0x005c5430; 0x0062bb48; 0x0062ba4c
    xmlData.SetValueObjectId(CXStr("PressedFlyby"), CXStr("Ui2DAnimation"), PressedFlyby); // 0x005c5430; 0x0062bb38; 0x0062ba4c
    xmlData.SetValueObjectId(CXStr("NormalDecal"), CXStr("Ui2DAnimation"), NormalDecal); // 0x005c5430; 0x0062bb2c; 0x0062ba4c
    xmlData.SetValueObjectId(CXStr("PressedDecal"), CXStr("Ui2DAnimation"), PressedDecal); // 0x005c5430; 0x0062bb1c; 0x0062ba4c
    xmlData.SetValueObjectId(CXStr("FlybyDecal"), CXStr("Ui2DAnimation"), FlybyDecal); // 0x005c5430; 0x0062bb10; 0x0062ba4c
    xmlData.SetValueObjectId(CXStr("DisabledDecal"), CXStr("Ui2DAnimation"), DisabledDecal); // 0x005c5430; 0x0062bb00; 0x0062ba4c
    xmlData.SetValueObjectId(CXStr("PressedFlybyDecal"), CXStr("Ui2DAnimation"), PressedFlybyDecal); // 0x005c5430; 0x0062baec; 0x0062ba4c
    return true;
}
