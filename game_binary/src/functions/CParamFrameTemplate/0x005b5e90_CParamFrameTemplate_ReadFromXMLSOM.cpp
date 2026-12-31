class CXMLSOMDocument;   // the virtual document parameter (CXMLData.h)
#include "CParamFrameTemplate.h"
#include "CParamClass.h"

class CXMLSOMDocument {   // definer's declaration (CXMLSOMDocument.h: GetValueObjectId(CXStr, CXStr, unsigned int&) 0x005c4ff0)
public:
    bool GetValueObjectId(CXStr cls, CXStr name, unsigned int& id);   // 0x005c4ff0
};
class CXMLSOMDocumentBase {   // definer's declaration (CXMLSOMDocumentBase.h: GetValue(CXStr, int&) 0x0058c8a0)
public:
    bool GetValue(CXStr name, int& value);   // 0x0058c8a0
};
// 0x005b5e90 CParamFrameTemplate::ReadFromXMLSOM (Mac, MMOBUGS EQClasses.h:3187): CParamClass's part (0x005b2620), the thirteen piece
// ids (Ui2DAnimation object ids, CXMLSOMDocument::GetValueObjectId 0x005c4ff0), then the four overlaps
// (CXMLSOMDocumentBase::GetValue 0x0058c8a0); returns true


#pragma optimize("t", on)

#include "CXStr.h"



bool CParamFrameTemplate::ReadFromXMLSOM(CXMLSOMDocument& xmlDocument)   // 0x005b5e90
{
    CParamClass::ReadFromXMLSOM(xmlDocument); // 0x005b2620
    xmlDocument.GetValueObjectId(CXStr("TopLeft"), CXStr("Ui2DAnimation"), *(unsigned int*)(&TopLeft));   // 0x005c4ff0; 0x0062bc6c; 0x0062ba4c
    xmlDocument.GetValueObjectId(CXStr("Top"), CXStr("Ui2DAnimation"), *(unsigned int*)(&Top));   // 0x005c4ff0; 0x0062bc68; 0x0062ba4c
    xmlDocument.GetValueObjectId(CXStr("TopRight"), CXStr("Ui2DAnimation"), *(unsigned int*)(&TopRight));   // 0x005c4ff0; 0x0062bc5c; 0x0062ba4c
    xmlDocument.GetValueObjectId(CXStr("RightTop"), CXStr("Ui2DAnimation"), *(unsigned int*)(&RightTop));   // 0x005c4ff0; 0x0062bc50; 0x0062ba4c
    xmlDocument.GetValueObjectId(CXStr("Right"), CXStr("Ui2DAnimation"), *(unsigned int*)(&Right));   // 0x005c4ff0; 0x0062bc48; 0x0062ba4c
    xmlDocument.GetValueObjectId(CXStr("RightBottom"), CXStr("Ui2DAnimation"), *(unsigned int*)(&RightBottom));   // 0x005c4ff0; 0x0062bc3c; 0x0062ba4c
    xmlDocument.GetValueObjectId(CXStr("BottomRight"), CXStr("Ui2DAnimation"), *(unsigned int*)(&BottomRight));   // 0x005c4ff0; 0x0062bc30; 0x0062ba4c
    xmlDocument.GetValueObjectId(CXStr("Bottom"), CXStr("Ui2DAnimation"), *(unsigned int*)(&Bottom));   // 0x005c4ff0; 0x0062bc28; 0x0062ba4c
    xmlDocument.GetValueObjectId(CXStr("BottomLeft"), CXStr("Ui2DAnimation"), *(unsigned int*)(&BottomLeft));   // 0x005c4ff0; 0x0062bc1c; 0x0062ba4c
    xmlDocument.GetValueObjectId(CXStr("LeftTop"), CXStr("Ui2DAnimation"), *(unsigned int*)(&LeftTop));   // 0x005c4ff0; 0x0062bc14; 0x0062ba4c
    xmlDocument.GetValueObjectId(CXStr("Left"), CXStr("Ui2DAnimation"), *(unsigned int*)(&Left));   // 0x005c4ff0; 0x0062bc0c; 0x0062ba4c
    xmlDocument.GetValueObjectId(CXStr("LeftBottom"), CXStr("Ui2DAnimation"), *(unsigned int*)(&LeftBottom));   // 0x005c4ff0; 0x0062bc00; 0x0062ba4c
    xmlDocument.GetValueObjectId(CXStr("Middle"), CXStr("Ui2DAnimation"), *(unsigned int*)(&Middle));   // 0x005c4ff0; 0x0062bbf8; 0x0062ba4c
    ((CXMLSOMDocumentBase*)&xmlDocument)->GetValue(CXStr("OverlapLeft"), OverlapLeft);   // 0x0058c8a0; 0x0062bbec
    ((CXMLSOMDocumentBase*)&xmlDocument)->GetValue(CXStr("OverlapTop"), OverlapTop);   // 0x0058c8a0; 0x0062bbe0
    ((CXMLSOMDocumentBase*)&xmlDocument)->GetValue(CXStr("OverlapRight"), OverlapRight);   // 0x0058c8a0; 0x0062bbd0
    ((CXMLSOMDocumentBase*)&xmlDocument)->GetValue(CXStr("OverlapBottom"), OverlapBottom);   // 0x0058c8a0; 0x0062bbc0
    return true;
}
