class CXMLSOMDocument;   // the virtual document parameter (CXMLData.h)
#include "CParamSuiteDefaults.h"

#include "CXMLSOMDocument.h"
// 0x005c1210 CParamSuiteDefaults::WriteToXMLSOM (Mac, MMOBUGS EQClasses.h:3568): CParamClass's part (0x005b2660), DefaultWindowDrawTemplate
// (a WindowDrawTemplate object id) and the six cursor ids (Ui2DAnimation object ids), each by
// CXMLSOMDocument::SetValueObjectId 0x005c5430; returns true



#pragma optimize("t", on)

#include "CXStr.h"



bool CParamSuiteDefaults::WriteToXMLSOM(CXMLSOMDocument& xmlData)   // 0x005c1210
{
    CParamClass::WriteToXMLSOM(xmlData);   // 0x005b2660 (the base-class member, called directly)
    xmlData.SetValueObjectId(CXStr("DefaultWindowDrawTemplate"), CXStr("WindowDrawTemplate"), DefaultWindowDrawTemplate);  // 0x005c5430; 0x0062c110; 0x0062b9d0
    xmlData.SetValueObjectId(CXStr("CursorDefault"), CXStr("Ui2DAnimation"), CursorDefault); // 0x005c5430; 0x0062c100; 0x0062ba4c
    xmlData.SetValueObjectId(CXStr("CursorResizeNS"), CXStr("Ui2DAnimation"), CursorResizeNS); // 0x005c5430; 0x0062c0f0; 0x0062ba4c
    xmlData.SetValueObjectId(CXStr("CursorResizeEW"), CXStr("Ui2DAnimation"), CursorResizeEW); // 0x005c5430; 0x0062c0e0; 0x0062ba4c
    xmlData.SetValueObjectId(CXStr("CursorResizeNESW"), CXStr("Ui2DAnimation"), CursorResizeNESW); // 0x005c5430; 0x0062c0cc; 0x0062ba4c
    xmlData.SetValueObjectId(CXStr("CursorResizeNWSE"), CXStr("Ui2DAnimation"), CursorResizeNWSE); // 0x005c5430; 0x0062c0b8; 0x0062ba4c
    xmlData.SetValueObjectId(CXStr("CursorDrag"), CXStr("Ui2DAnimation"), CursorDrag); // 0x005c5430; 0x0062c0ac; 0x0062ba4c
    return true;
}
