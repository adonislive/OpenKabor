class CXMLSOMDocument;   // the virtual document parameter (CXMLData.h)
#include "CParamInvSlot.h"
#include "CXMLSOMDocument.h"   // the document (its SetValue 0x0058d2b0 is CXMLSOMDocumentBase's; SetValueObjectId 0x005c5430)
#include "CParamControl.h"

// 0x005be4c0 CParamInvSlot::WriteToXMLSOM (Mac, MMOBUGS EQClasses.h:3236): writes the CParamControl part
// (CParamControl::WriteToXMLSOM 0x005bae30), EQType (CXMLSOMDocumentBase::SetValue 0x0058d2b0), Background (the id of a
// "Ui2DAnimation" object, CXMLSOMDocument::SetValueObjectId 0x005c5430), then the item offsets (SetValue 0x0058d2b0); returns true


#pragma optimize("t", on)

#include "CXStr.h"

bool CParamInvSlot::WriteToXMLSOM(CXMLSOMDocument& doc)   // 0x005be4c0
{
    CParamControl::WriteToXMLSOM(doc); // 0x005bae30
    doc.SetValue(CXStr("EQType"), EQType); // 0x0058d2b0; 0x0062bf74
    doc.SetValueObjectId(CXStr("Background"), CXStr("Ui2DAnimation"), Background); // 0x005c5430; 0x0062bba0; 0x0062ba4c
    doc.SetValue(CXStr("ItemOffsetX"), ItemOffsetX); // 0x0058d2b0; 0x0062bfb0
    doc.SetValue(CXStr("ItemOffsetY"), ItemOffsetY); // 0x0058d2b0; 0x0062bfa4
    return true;
}
