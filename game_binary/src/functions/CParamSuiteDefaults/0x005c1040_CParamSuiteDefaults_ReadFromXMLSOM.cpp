class CXMLSOMDocument;   // the virtual document parameter (CXMLData.h)
#include "CParamSuiteDefaults.h"
#include "CParamClass.h"

#include "CXMLSOMDocument.h"
// 0x005c1040 CParamSuiteDefaults::ReadFromXMLSOM (Mac, MMOBUGS EQClasses.h:3567): CParamClass's part (0x005b2620), DefaultWindowDrawTemplate
// (a WindowDrawTemplate object id) and the six cursor ids (Ui2DAnimation object ids), each by
// CXMLSOMDocument::GetValueObjectId 0x005c4ff0; returns true


#pragma optimize("t", on)

#include "CXStr.h"



bool CParamSuiteDefaults::ReadFromXMLSOM(CXMLSOMDocument& xmlDocument)   // 0x005c1040
{
    CParamClass::ReadFromXMLSOM(xmlDocument); // 0x005b2620
    xmlDocument.GetValueObjectId(CXStr("DefaultWindowDrawTemplate"), CXStr("WindowDrawTemplate"), *(unsigned int*)&DefaultWindowDrawTemplate);  // 0x005c4ff0; 0x0062c110; 0x0062b9d0
    xmlDocument.GetValueObjectId(CXStr("CursorDefault"), CXStr("Ui2DAnimation"), *(unsigned int*)&CursorDefault);   // 0x005c4ff0; 0x0062c100; 0x0062ba4c
    xmlDocument.GetValueObjectId(CXStr("CursorResizeNS"), CXStr("Ui2DAnimation"), *(unsigned int*)&CursorResizeNS);   // 0x005c4ff0; 0x0062c0f0; 0x0062ba4c
    xmlDocument.GetValueObjectId(CXStr("CursorResizeEW"), CXStr("Ui2DAnimation"), *(unsigned int*)&CursorResizeEW);   // 0x005c4ff0; 0x0062c0e0; 0x0062ba4c
    xmlDocument.GetValueObjectId(CXStr("CursorResizeNESW"), CXStr("Ui2DAnimation"), *(unsigned int*)&CursorResizeNESW);   // 0x005c4ff0; 0x0062c0cc; 0x0062ba4c
    xmlDocument.GetValueObjectId(CXStr("CursorResizeNWSE"), CXStr("Ui2DAnimation"), *(unsigned int*)&CursorResizeNWSE);   // 0x005c4ff0; 0x0062c0b8; 0x0062ba4c
    xmlDocument.GetValueObjectId(CXStr("CursorDrag"), CXStr("Ui2DAnimation"), *(unsigned int*)&CursorDrag);   // 0x005c4ff0; 0x0062c0ac; 0x0062ba4c
    return true;
}
