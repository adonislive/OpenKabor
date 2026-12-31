class CXMLSOMDocument;   // the virtual document parameter (CXMLData.h)
#include "CParamInvSlot.h"
#include "CParamControl.h"

#include "CXMLSOMDocument.h"   // the document (its GetValue 0x0058c8a0 is CXMLSOMDocumentBase's; GetValueObjectId 0x005c4ff0)
// 0x005be3e0 CParamInvSlot::ReadFromXMLSOM (Mac, MMOBUGS EQClasses.h:3235): reads the CParamControl part
// (CParamControl::ReadFromXMLSOM 0x005bad10), EQType (CXMLSOMDocumentBase::GetValue 0x0058c8a0), Background (the id of a
// "Ui2DAnimation" object, CXMLSOMDocument::GetValueObjectId 0x005c4ff0), then the item offsets (GetValue 0x0058c8a0); returns true

#pragma optimize("t", on)

#include "CXStr.h"

bool CParamInvSlot::ReadFromXMLSOM(CXMLSOMDocument& doc)   // 0x005be3e0
{
    CParamControl::ReadFromXMLSOM(doc); // 0x005bad10
    doc.GetValue(CXStr("EQType"), EQType);   // 0x0058c8a0; 0x0062bf74
    doc.GetValueObjectId(CXStr("Background"), CXStr("Ui2DAnimation"), *(unsigned int*)&Background);   // 0x005c4ff0; 0x0062bba0; 0x0062ba4c
    doc.GetValue(CXStr("ItemOffsetX"), ItemOffsetX);   // 0x0058c8a0; 0x0062bfb0
    doc.GetValue(CXStr("ItemOffsetY"), ItemOffsetY);   // 0x0058c8a0; 0x0062bfa4
    return true;
}
