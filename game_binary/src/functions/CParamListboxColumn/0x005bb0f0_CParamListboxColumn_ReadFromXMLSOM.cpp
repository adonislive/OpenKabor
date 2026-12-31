class CXMLSOMDocument;   // the virtual document parameter (CXMLData.h)
#include "CParamListboxColumn.h"
#include "CParamClass.h"

class CXMLSOMDocumentBase {   // definers' declarations (CXMLSOMDocumentBase.h: 0x0058c700 / 0x0058c8a0 / 0x0058c990)
public:
    bool GetValue(CXStr name, CXStr& value);                   // 0x0058c700
    bool GetValue(CXStr name, int& value);                     // 0x0058c8a0
    bool GetValue(CXStr name, bool& value);                    // 0x0058c990
};
class CXMLSOMDocument {   // definer's declaration (CXMLSOMDocument.h: 0x005c4ff0)
public:
    bool GetValueObjectId(CXStr cls, CXStr name, unsigned int& id);                  // 0x005c4ff0
};
// 0x005bb0f0 CParamListboxColumn::ReadFromXMLSOM (Mac, MMOBUGS EQClasses.h:3283): CParamClass's part (0x005b2620), Header (a
// FrameTemplate object id: CXMLSOMDocument::GetValueObjectId 0x005c4ff0), Heading, Width, Sortable, DataType
// (CXMLSOMDocumentBase::GetValue 0x0058c700 / 0x0058c8a0 / 0x0058c990); returns true


#pragma optimize("t", on)

#include "CXStr.h"



bool CParamListboxColumn::ReadFromXMLSOM(CXMLSOMDocument& xmlDocument)   // 0x005bb0f0
{
    CParamClass::ReadFromXMLSOM(xmlDocument); // 0x005b2620
    xmlDocument.GetValueObjectId(CXStr("Header"), CXStr("FrameTemplate"), *(unsigned int*)(&Header));  // 0x005c4ff0; 0x0062be9c; 0x0062b9fc
    ((CXMLSOMDocumentBase*)&xmlDocument)->GetValue(CXStr("Heading"), Heading);   // 0x0058c700; 0x0062be94
    ((CXMLSOMDocumentBase*)&xmlDocument)->GetValue(CXStr("Width"), Width);   // 0x0058c8a0; 0x005fea4c
    ((CXMLSOMDocumentBase*)&xmlDocument)->GetValue(CXStr("Sortable"), *(bool*)&Sortable);   // 0x0058c990; 0x0062be88
    ((CXMLSOMDocumentBase*)&xmlDocument)->GetValue(CXStr("DataType"), DataType);   // 0x0058c700; 0x0062be7c
    return true;
}
#pragma optimize("", on)
