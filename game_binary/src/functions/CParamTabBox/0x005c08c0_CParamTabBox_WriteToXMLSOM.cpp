class CXMLSOMDocument;   // the virtual document parameter (CXMLData.h)
#include "CParamTabBox.h"
#include "CParamControl.h"

#include "CXMLSOMDocument.h"
// 0x005c08c0 CParamTabBox::WriteToXMLSOM (Mac, MMOBUGS EQClasses.h:3584): CParamControl's part (0x005bae30), TabBorderTemplate and
// PageBorderTemplate (FrameTemplate object ids: CXMLSOMDocument::SetValueObjectId 0x005c5430), Pages (Page object ids:
// SetValueObjectId 0x005c5720); returns true


#pragma optimize("t", on)

#include "CXStr.h"



bool CParamTabBox::WriteToXMLSOM(CXMLSOMDocument& parentElement)   // 0x005c08c0
{
    CParamControl::WriteToXMLSOM(parentElement); // 0x005bae30
    parentElement.SetValueObjectId(CXStr("TabBorderTemplate"), CXStr("FrameTemplate"), TabBorderTemplate);  // 0x005c5430; 0x0062c054; 0x0062b9fc
    parentElement.SetValueObjectId(CXStr("PageBorderTemplate"), CXStr("FrameTemplate"), PageBorderTemplate);  // 0x005c5430; 0x0062c040; 0x0062b9fc
    parentElement.SetValueObjectId(CXStr("Pages"), CXStr("Page"), *(ArrayClass2<unsigned int>*)&Pages);   // 0x005c5720; 0x0062c038; 0x0062b8ec
    return true;
}
#pragma optimize("", on)
