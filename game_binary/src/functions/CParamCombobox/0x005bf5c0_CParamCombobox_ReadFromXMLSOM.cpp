class CXMLSOMDocument;   // the virtual document parameter (CXMLData.h)
#include "CParamCombobox.h"
#include "CParamControl.h"

#include "CXMLSOMDocument.h"
// 0x005bf5c0 CParamCombobox::ReadFromXMLSOM (Mac, MMOBUGS EQClasses.h:3125): CParamControl's part (0x005bad10), Button (a
// ButtonDrawTemplate object id: CXMLSOMDocument::GetValueObjectId 0x005c4ff0), ListHeight (CXMLSOMDocumentBase::GetValue 0x0058c8a0),
// Choices (GetValue 0x0058cec0); returns true

#pragma optimize("t", on)

#include "CXStr.h"



bool CParamCombobox::ReadFromXMLSOM(CXMLSOMDocument& xmlDocument)   // 0x005bf5c0
{
    CParamControl::ReadFromXMLSOM(xmlDocument); // 0x005bad10
    xmlDocument.GetValueObjectId(CXStr("Button"), CXStr("ButtonDrawTemplate"), *(unsigned int*)&Button);  // 0x005c4ff0; strings 0x0062b93c / 0x0062ba38
    xmlDocument.GetValue(CXStr("ListHeight"), ListHeight);   // 0x0058c8a0; 0x0062bfe0
    xmlDocument.GetValue(CXStr("Choices"), Choices);   // 0x0058cec0; 0x0062bfd8
    return true;
}
