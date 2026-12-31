class CXMLSOMDocument;   // the virtual document parameter (CXMLData.h)
#include "CParamStaticFrame.h"
#include "CParamStaticScreenPiece.h"

class CXMLSOMDocument {   // the definer's class (CXMLSOMDocument.h: ?SetValueObjectId@CXMLSOMDocument@@QAE_NVCXStr@@0I@Z, 0x005c5430; declared here with only the member this file needs)
public:
    bool SetValueObjectId(CXStr cls, CXStr name, unsigned int id);
};
// 0x005ba200 CParamStaticFrame::WriteToXMLSOM (Mac, MMOBUGS EQClasses.h:3490): CParamStaticScreenPiece's part (0x005b99b0), then
// FrameTemplate as a FrameTemplate object id (CXMLSOMDocument::SetValueObjectId 0x005c5430); returns true

#pragma optimize("t", on)

#include "CXStr.h"



bool CParamStaticFrame::WriteToXMLSOM(CXMLSOMDocument& xmlData)   // 0x005ba200
{
    CParamStaticScreenPiece::WriteToXMLSOM(xmlData); // 0x005b99b0
    xmlData.SetValueObjectId(CXStr("FrameTemplate"), CXStr("FrameTemplate"), FrameTemplate);  // 0x005c5430; 0x0062b9fc
    return true;
}
