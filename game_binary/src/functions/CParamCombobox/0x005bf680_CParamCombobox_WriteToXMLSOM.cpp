class CXMLSOMDocument;   // the virtual document parameter (CXMLData.h)
#include "CParamCombobox.h"
#include "CParamControl.h"

#include "CXMLSOMDocument.h"
// 0x005bf680 CParamCombobox::WriteToXMLSOM (Mac, MMOBUGS EQClasses.h:3126): CParamControl's part (0x005bae30), Button (a
// ButtonDrawTemplate object id: CXMLSOMDocument::SetValueObjectId 0x005c5430), ListHeight (CXMLSOMDocumentBase::SetValue 0x0058d2b0),
// Choices (SetValue 0x0058d440); returns true

#pragma optimize("t", on)

#include "CXStr.h"



bool CParamCombobox::WriteToXMLSOM(CXMLSOMDocument& xmlData)   // 0x005bf680
{
    CParamControl::WriteToXMLSOM(xmlData); // 0x005bae30
    xmlData.SetValueObjectId(CXStr("Button"), CXStr("ButtonDrawTemplate"), Button);  // 0x005c5430; 0x0062b93c; 0x0062ba38
    xmlData.SetValue(CXStr("ListHeight"), ListHeight); // 0x0058d2b0; 0x0062bfe0
    xmlData.SetValue(CXStr("Choices"), Choices);   // 0x0058d440; 0x0062bfd8
    return true;
}
