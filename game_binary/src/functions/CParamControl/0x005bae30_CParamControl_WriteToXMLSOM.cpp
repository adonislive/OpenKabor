class CXMLSOMDocument;   // the virtual document parameter (CXMLData.h)
#include "CXMLSOMDocumentBase.h"

class CXMLSOMDocument {   // the definer's class (CXMLSOMDocument.h: ?SetValueObjectId@CXMLSOMDocument@@QAE_NVCXStr@@0I@Z, 0x005c5430; declared here with only the member this file needs)
public:
    bool SetValueObjectId(CXStr cls, CXStr name, unsigned int id);
};
// 0x005bae30 CParamControl::WriteToXMLSOM (Mac, MMOBUGS EQClasses.h:3142): CParamScreenPiece's part (0x005b91e0), the four style
// flags (CXMLSOMDocumentBase::SetValue 0x0058d370), TooltipReference (SetValue 0x0058d0e0), DrawTemplate (a WindowDrawTemplate object
// id: CXMLSOMDocument::SetValueObjectId 0x005c5430); returns true

#include "Interlocked.h"

#pragma optimize("t", on)

#include "CXStr.h"



#include "CParamControl.h"
bool CParamControl::WriteToXMLSOM(CXMLSOMDocument& doc)   // 0x005bae30
{
    CParamScreenPiece::WriteToXMLSOM(doc);   // 0x005b91e0 (the base-class member, called directly)
    ((CXMLSOMDocumentBase*)&doc)->SetValue(CXStr("Style_VScroll"), Style_VScroll); // 0x0058d370; 0x0062be6c
    ((CXMLSOMDocumentBase*)&doc)->SetValue(CXStr("Style_HScroll"), Style_HScroll); // 0x0058d370; 0x0062be5c
    ((CXMLSOMDocumentBase*)&doc)->SetValue(CXStr("Style_Transparent"), Style_Transparent); // 0x0058d370; 0x0062be48
    ((CXMLSOMDocumentBase*)&doc)->SetValue(CXStr("Style_Border"), Style_Border); // 0x0058d370; 0x0062be38
    ((CXMLSOMDocumentBase*)&doc)->SetValue(CXStr("TooltipReference"), TooltipReference); // 0x0058d0e0; 0x0062be24
    doc.SetValueObjectId(CXStr("DrawTemplate"), CXStr("WindowDrawTemplate"), DrawTemplate);  // 0x005c5430; 0x0062be14; 0x0062b9d0
    return true;
}
