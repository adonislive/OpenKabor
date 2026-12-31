class CXMLSOMDocument;   // the virtual document parameter (CXMLData.h)
#include "CParamTabBox.h"
#include "CParamControl.h"

#include "CXMLSOMDocument.h"
// 0x005c07c0 CParamTabBox::ReadFromXMLSOM (Mac, MMOBUGS EQClasses.h:3583): CParamControl's part (0x005bad10), TabBorderTemplate and
// PageBorderTemplate (FrameTemplate object ids: CXMLSOMDocument::GetValueObjectId 0x005c4ff0), Pages (Page object ids:
// GetValueObjectId 0x005c5150); returns true


#pragma optimize("t", on)

#include "CXStr.h"



bool CParamTabBox::ReadFromXMLSOM(CXMLSOMDocument& xmlDocument)   // 0x005c07c0
{
    CParamControl::ReadFromXMLSOM(xmlDocument); // 0x005bad10
    xmlDocument.GetValueObjectId(CXStr("TabBorderTemplate"), CXStr("FrameTemplate"), *(unsigned int*)&TabBorderTemplate);  // 0x005c4ff0; 0x0062c054; 0x0062b9fc
    xmlDocument.GetValueObjectId(CXStr("PageBorderTemplate"), CXStr("FrameTemplate"), *(unsigned int*)&PageBorderTemplate);  // 0x005c4ff0; 0x0062c040; 0x0062b9fc
    xmlDocument.GetValueObjectId(CXStr("Pages"), CXStr("Page"), *(ArrayClass2<unsigned int>*)&Pages);   // 0x005c5150; 0x0062c038; 0x0062b8ec
    return true;
}
