class CXMLSOMDocument;   // the virtual document parameter (CXMLData.h)
#include "CParamFrameTemplate.h"
#include "CXMLSOMDocumentBase.h"
#include "CParamClass.h"
class CXMLSOMDocument {   // the definer's class (CXMLSOMDocument.h: ?SetValueObjectId@CXMLSOMDocument@@QAE_NVCXStr@@0I@Z, 0x005c5430; declared here with only the member this file needs)
public:
    bool SetValueObjectId(CXStr cls, CXStr name, unsigned int id);
};
// 0x005b6230 CParamFrameTemplate::WriteToXMLSOM (Mac, MMOBUGS EQClasses.h:3188): CParamClass's part (0x005b2660), the thirteen piece
// ids (Ui2DAnimation object ids, CXMLSOMDocument::SetValueObjectId 0x005c5430), then the four overlaps
// (CXMLSOMDocumentBase::SetValue 0x0058d2b0); returns true


#pragma optimize("t", on)

#include "CXStr.h"



bool CParamFrameTemplate::WriteToXMLSOM(CXMLSOMDocument& xmlData)   // 0x005b6230
{
    CParamClass::WriteToXMLSOM(xmlData); // 0x005b2660
    xmlData.SetValueObjectId(CXStr("TopLeft"), CXStr("Ui2DAnimation"), TopLeft); // 0x005c5430; 0x0062bc6c; 0x0062ba4c
    xmlData.SetValueObjectId(CXStr("Top"), CXStr("Ui2DAnimation"), Top); // 0x005c5430; 0x0062bc68; 0x0062ba4c
    xmlData.SetValueObjectId(CXStr("TopRight"), CXStr("Ui2DAnimation"), TopRight); // 0x005c5430; 0x0062bc5c; 0x0062ba4c
    xmlData.SetValueObjectId(CXStr("RightTop"), CXStr("Ui2DAnimation"), RightTop); // 0x005c5430; 0x0062bc50; 0x0062ba4c
    xmlData.SetValueObjectId(CXStr("Right"), CXStr("Ui2DAnimation"), Right); // 0x005c5430; 0x0062bc48; 0x0062ba4c
    xmlData.SetValueObjectId(CXStr("RightBottom"), CXStr("Ui2DAnimation"), RightBottom); // 0x005c5430; 0x0062bc3c; 0x0062ba4c
    xmlData.SetValueObjectId(CXStr("BottomRight"), CXStr("Ui2DAnimation"), BottomRight); // 0x005c5430; 0x0062bc30; 0x0062ba4c
    xmlData.SetValueObjectId(CXStr("Bottom"), CXStr("Ui2DAnimation"), Bottom); // 0x005c5430; 0x0062bc28; 0x0062ba4c
    xmlData.SetValueObjectId(CXStr("BottomLeft"), CXStr("Ui2DAnimation"), BottomLeft); // 0x005c5430; 0x0062bc1c; 0x0062ba4c
    xmlData.SetValueObjectId(CXStr("LeftTop"), CXStr("Ui2DAnimation"), LeftTop); // 0x005c5430; 0x0062bc14; 0x0062ba4c
    xmlData.SetValueObjectId(CXStr("Left"), CXStr("Ui2DAnimation"), Left); // 0x005c5430; 0x0062bc0c; 0x0062ba4c
    xmlData.SetValueObjectId(CXStr("LeftBottom"), CXStr("Ui2DAnimation"), LeftBottom); // 0x005c5430; 0x0062bc00; 0x0062ba4c
    xmlData.SetValueObjectId(CXStr("Middle"), CXStr("Ui2DAnimation"), Middle); // 0x005c5430; 0x0062bbf8; 0x0062ba4c
    ((CXMLSOMDocumentBase*)&xmlData)->SetValue(CXStr("OverlapLeft"), OverlapLeft); // 0x0058d2b0; 0x0062bbec
    ((CXMLSOMDocumentBase*)&xmlData)->SetValue(CXStr("OverlapTop"), OverlapTop); // 0x0058d2b0; 0x0062bbe0
    ((CXMLSOMDocumentBase*)&xmlData)->SetValue(CXStr("OverlapRight"), OverlapRight); // 0x0058d2b0; 0x0062bbd0
    ((CXMLSOMDocumentBase*)&xmlData)->SetValue(CXStr("OverlapBottom"), OverlapBottom); // 0x0058d2b0; 0x0062bbc0
    return true;
}
#pragma optimize("", on)
