class CXMLSOMDocument;   // the virtual document parameter (CXMLData.h)
#include "CXStr.h"   // first, before any optimize pragma: CXStr's out-of-line ~CXStr / copy ctor take the binary's /Os forms (CXStr checklist item 15)
// 0x005bad10 CParamControl::ReadFromXMLSOM (Mac, MMOBUGS EQClasses.h:3141): CParamScreenPiece's part (0x005b8ae0), the four style
// flags (CXMLSOMDocumentBase::GetValue 0x0058c990), TooltipReference (GetValue 0x0058c700), DrawTemplate (a WindowDrawTemplate object
// id: CXMLSOMDocument::GetValueObjectId 0x005c4ff0); returns true

#pragma optimize("t", on)




#include "CParamControl.h"
class CXMLSOMDocumentBase {   // definers' declarations (CXMLSOMDocumentBase.h: 0x0058c700 / 0x0058c990)
public:
    bool GetValue(CXStr name, CXStr& value);                   // 0x0058c700
    bool GetValue(CXStr name, bool& value);                    // 0x0058c990
};
class CXMLSOMDocument {   // definer's declaration (CXMLSOMDocument.h: 0x005c4ff0)
public:
    bool GetValueObjectId(CXStr cls, CXStr name, unsigned int& id);                  // 0x005c4ff0
};
bool CParamControl::ReadFromXMLSOM(CXMLSOMDocument& xmlDocument)   // 0x005bad10
{
    CParamScreenPiece::ReadFromXMLSOM(xmlDocument);   // 0x005b8ae0 (the base-class member, called directly)
    ((CXMLSOMDocumentBase*)&xmlDocument)->GetValue(CXStr("Style_VScroll"), Style_VScroll);   // 0x0058c990; 0x0062be6c
    ((CXMLSOMDocumentBase*)&xmlDocument)->GetValue(CXStr("Style_HScroll"), Style_HScroll);   // 0x0058c990; 0x0062be5c
    ((CXMLSOMDocumentBase*)&xmlDocument)->GetValue(CXStr("Style_Transparent"), Style_Transparent);   // 0x0058c990; 0x0062be48
    ((CXMLSOMDocumentBase*)&xmlDocument)->GetValue(CXStr("Style_Border"), Style_Border);   // 0x0058c990; 0x0062be38
    ((CXMLSOMDocumentBase*)&xmlDocument)->GetValue(CXStr("TooltipReference"), TooltipReference);   // 0x0058c700; 0x0062be24
    ((CXMLSOMDocument*)&xmlDocument)->GetValueObjectId(CXStr("DrawTemplate"), CXStr("WindowDrawTemplate"), *(unsigned int*)(&DrawTemplate));  // 0x005c4ff0; 0x0062be14; 0x0062b9d0
    return true;
}
