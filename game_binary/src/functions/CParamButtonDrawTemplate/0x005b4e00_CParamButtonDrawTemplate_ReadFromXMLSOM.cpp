class CXMLSOMDocument;   // the virtual document parameter (CXMLData.h)
#include "CXStr.h"   // first, before any optimize pragma: CXStr's out-of-line ~CXStr / copy ctor take the binary's /Os forms (CXStr checklist item 15)

// 0x005b4e00 CParamButtonDrawTemplate::ReadFromXMLSOM (Mac, MMOBUGS EQClasses.h:3093): CParamClass's part (0x005b2620), then the ten
// animation ids, each a Ui2DAnimation object id (CXMLSOMDocument::GetValueObjectId 0x005c4ff0); returns true


#pragma optimize("t", on)




#include "CParamButtonDrawTemplate.h"
#include "CParamClass.h"
class CXMLSOMDocument {   // definer's declaration (CXMLSOMDocument.h: GetValueObjectId(CXStr, CXStr, unsigned int&) 0x005c4ff0)
public:
    bool GetValueObjectId(CXStr cls, CXStr name, unsigned int& id);   // 0x005c4ff0
};
bool CParamButtonDrawTemplate::ReadFromXMLSOM(CXMLSOMDocument& xmlDocument)   // 0x005b4e00
{
    CParamClass::ReadFromXMLSOM(xmlDocument); // 0x005b2620
    xmlDocument.GetValueObjectId(CXStr("Normal"), CXStr("Ui2DAnimation"), *(unsigned int*)&Normal);   // 0x005c4ff0; 0x0062bb64; 0x0062ba4c
    xmlDocument.GetValueObjectId(CXStr("Pressed"), CXStr("Ui2DAnimation"), *(unsigned int*)&Pressed);   // 0x005c4ff0; 0x0062bb5c; 0x0062ba4c
    xmlDocument.GetValueObjectId(CXStr("Flyby"), CXStr("Ui2DAnimation"), *(unsigned int*)&Flyby);   // 0x005c4ff0; 0x0062bb54; 0x0062ba4c
    xmlDocument.GetValueObjectId(CXStr("Disabled"), CXStr("Ui2DAnimation"), *(unsigned int*)&Disabled);   // 0x005c4ff0; 0x0062bb48; 0x0062ba4c
    xmlDocument.GetValueObjectId(CXStr("PressedFlyby"), CXStr("Ui2DAnimation"), *(unsigned int*)&PressedFlyby);   // 0x005c4ff0; 0x0062bb38; 0x0062ba4c
    xmlDocument.GetValueObjectId(CXStr("NormalDecal"), CXStr("Ui2DAnimation"), *(unsigned int*)&NormalDecal);   // 0x005c4ff0; 0x0062bb2c; 0x0062ba4c
    xmlDocument.GetValueObjectId(CXStr("PressedDecal"), CXStr("Ui2DAnimation"), *(unsigned int*)&PressedDecal);   // 0x005c4ff0; 0x0062bb1c; 0x0062ba4c
    xmlDocument.GetValueObjectId(CXStr("FlybyDecal"), CXStr("Ui2DAnimation"), *(unsigned int*)&FlybyDecal);   // 0x005c4ff0; 0x0062bb10; 0x0062ba4c
    xmlDocument.GetValueObjectId(CXStr("DisabledDecal"), CXStr("Ui2DAnimation"), *(unsigned int*)&DisabledDecal);   // 0x005c4ff0; 0x0062bb00; 0x0062ba4c
    xmlDocument.GetValueObjectId(CXStr("PressedFlybyDecal"), CXStr("Ui2DAnimation"), *(unsigned int*)&PressedFlybyDecal);   // 0x005c4ff0; 0x0062baec; 0x0062ba4c
    return true;
}
