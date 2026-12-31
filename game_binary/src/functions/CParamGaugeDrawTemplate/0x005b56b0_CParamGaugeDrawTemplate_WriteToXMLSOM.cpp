class CXMLSOMDocument;   // the virtual document parameter (CXMLData.h)
#include "CParamGaugeDrawTemplate.h"
#include "CParamClass.h"

class CXMLSOMDocument {   // the definer's class (CXMLSOMDocument.h: ?SetValueObjectId@CXMLSOMDocument@@QAE_NVCXStr@@0I@Z, 0x005c5430; declared here with only the member this file needs)
public:
    bool SetValueObjectId(CXStr cls, CXStr name, unsigned int id);
};
// 0x005b56b0 CParamGaugeDrawTemplate::WriteToXMLSOM (Mac, MMOBUGS EQClasses.h:3220): CParamClass's part (0x005b2660), then the six
// animation ids, each as a Ui2DAnimation object id (CXMLSOMDocument::SetValueObjectId 0x005c5430); returns true


#pragma optimize("t", on)

#include "CXStr.h"



bool CParamGaugeDrawTemplate::WriteToXMLSOM(CXMLSOMDocument& xmlData)   // 0x005b56b0
{
    CParamClass::WriteToXMLSOM(xmlData); // 0x005b2660
    xmlData.SetValueObjectId(CXStr("Background"), CXStr("Ui2DAnimation"), Background); // 0x005c5430; 0x0062bba0; 0x0062ba4c
    xmlData.SetValueObjectId(CXStr("Fill"), CXStr("Ui2DAnimation"), Fill); // 0x005c5430; 0x0062bb98; 0x0062ba4c
    xmlData.SetValueObjectId(CXStr("Lines"), CXStr("Ui2DAnimation"), Lines); // 0x005c5430; 0x0062bb90; 0x0062ba4c
    xmlData.SetValueObjectId(CXStr("LinesFill"), CXStr("Ui2DAnimation"), LinesFill); // 0x005c5430; 0x0062bb84; 0x0062ba4c
    xmlData.SetValueObjectId(CXStr("EndCapRight"), CXStr("Ui2DAnimation"), EndCapRight); // 0x005c5430; 0x0062bb78; 0x0062ba4c
    xmlData.SetValueObjectId(CXStr("EndCapLeft"), CXStr("Ui2DAnimation"), EndCapLeft); // 0x005c5430; 0x0062bb6c; 0x0062ba4c
    return true;
}
