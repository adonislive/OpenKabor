class CXMLSOMDocument;   // the virtual document parameter (CXMLData.h)
#include "CParamGaugeDrawTemplate.h"
#include "CParamClass.h"

class CXMLSOMDocument {   // definer's declaration (CXMLSOMDocument.h: 0x005c4ff0)
public:
    bool GetValueObjectId(CXStr cls, CXStr name, unsigned int& id);                  // 0x005c4ff0
};
// 0x005b5510 CParamGaugeDrawTemplate::ReadFromXMLSOM (Mac, MMOBUGS EQClasses.h:3219): CParamClass's part (0x005b2620), then the six
// animation ids, each a Ui2DAnimation object id (CXMLSOMDocument::GetValueObjectId 0x005c4ff0); returns true


#pragma optimize("t", on)

#include "CXStr.h"



bool CParamGaugeDrawTemplate::ReadFromXMLSOM(CXMLSOMDocument& xmlDocument)   // 0x005b5510
{
    CParamClass::ReadFromXMLSOM(xmlDocument); // 0x005b2620
    xmlDocument.GetValueObjectId(CXStr("Background"), CXStr("Ui2DAnimation"), *(unsigned int*)(&Background));   // 0x005c4ff0; 0x0062bba0; 0x0062ba4c
    xmlDocument.GetValueObjectId(CXStr("Fill"), CXStr("Ui2DAnimation"), *(unsigned int*)(&Fill));   // 0x005c4ff0; 0x0062bb98; 0x0062ba4c
    xmlDocument.GetValueObjectId(CXStr("Lines"), CXStr("Ui2DAnimation"), *(unsigned int*)(&Lines));   // 0x005c4ff0; 0x0062bb90; 0x0062ba4c
    xmlDocument.GetValueObjectId(CXStr("LinesFill"), CXStr("Ui2DAnimation"), *(unsigned int*)(&LinesFill));   // 0x005c4ff0; 0x0062bb84; 0x0062ba4c
    xmlDocument.GetValueObjectId(CXStr("EndCapRight"), CXStr("Ui2DAnimation"), *(unsigned int*)(&EndCapRight));   // 0x005c4ff0; 0x0062bb78; 0x0062ba4c
    xmlDocument.GetValueObjectId(CXStr("EndCapLeft"), CXStr("Ui2DAnimation"), *(unsigned int*)(&EndCapLeft));   // 0x005c4ff0; 0x0062bb6c; 0x0062ba4c
    return true;
}
