class CXMLSOMDocument;   // the virtual document parameter (CXMLData.h)
#include "CParamListboxColumn.h"
#include "CXMLSOMDocumentBase.h"

class CXMLSOMDocument {   // the definer's class (CXMLSOMDocument.h: ?SetValueObjectId@CXMLSOMDocument@@QAE_NVCXStr@@0I@Z, 0x005c5430; declared here with only the member this file needs)
public:
    bool SetValueObjectId(CXStr cls, CXStr name, unsigned int id);
};
// 0x005bb1e0 CParamListboxColumn::WriteToXMLSOM (Mac, MMOBUGS EQClasses.h:3284): CParamClass's part (0x005b2660), Header (a
// FrameTemplate object id: CXMLSOMDocument::SetValueObjectId 0x005c5430), Heading, Width, Sortable, DataType
// (CXMLSOMDocumentBase::SetValue 0x0058d0e0 / 0x0058d2b0 / 0x0058d370); returns true

#include "Interlocked.h"


#pragma optimize("t", on)

#include "CXStr.h"




bool CParamListboxColumn::WriteToXMLSOM(CXMLSOMDocument& xmlData)   // 0x005bb1e0
{
    CParamClass::WriteToXMLSOM(xmlData);   // 0x005b2660 (the base-class member, called directly)
    xmlData.SetValueObjectId(CXStr("Header"), CXStr("FrameTemplate"), Header);  // 0x005c5430; 0x0062be9c; 0x0062b9fc
    ((CXMLSOMDocumentBase*)&xmlData)->SetValue(CXStr("Heading"), Heading); // 0x0058d0e0; 0x0062be94
    ((CXMLSOMDocumentBase*)&xmlData)->SetValue(CXStr("Width"), Width); // 0x0058d2b0; 0x005fea4c
    ((CXMLSOMDocumentBase*)&xmlData)->SetValue(CXStr("Sortable"), *(bool*)&(Sortable)); // 0x0058d370; 0x0062be88
    ((CXMLSOMDocumentBase*)&xmlData)->SetValue(CXStr("DataType"), DataType); // 0x0058d0e0; 0x0062be7c
    return true;
}
