class CXMLSOMDocument;   // the virtual document parameter (CXMLData.h)
#include "CParamStaticFrame.h"
#include "CParamStaticScreenPiece.h"

class CXMLSOMDocument {   // definer's declaration (CXMLSOMDocument.h; ?GetValueObjectId@CXMLSOMDocument@@QAE_NVCXStr@@0AAI@Z)
public:
    bool GetValueObjectId(CXStr cls, CXStr name, unsigned int& id);   // 0x005c4ff0
};
// 0x005ba180 CParamStaticFrame::ReadFromXMLSOM (Mac, MMOBUGS EQClasses.h:3489): CParamStaticScreenPiece's part (0x005b9970), then
// FrameTemplate, a FrameTemplate object id (CXMLSOMDocument::GetValueObjectId 0x005c4ff0); returns true

#pragma optimize("t", on)

#include "CXStr.h"


bool CParamStaticFrame::ReadFromXMLSOM(CXMLSOMDocument& xmlDocument)   // 0x005ba180
{
    CParamStaticScreenPiece::ReadFromXMLSOM(xmlDocument); // 0x005b9970
    xmlDocument.GetValueObjectId(CXStr("FrameTemplate"), CXStr("FrameTemplate"), *(unsigned int*)&FrameTemplate);  // 0x005c4ff0; string 0x0062b9fc
    return true;
}
