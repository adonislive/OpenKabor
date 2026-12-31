class CXMLSOMDocument;   // the virtual document parameter (CXMLData.h)
#include "CParamScreen.h"
#include "CParamControl.h"

#include "CXMLSOMDocument.h"
// 0x005c0c10 CParamScreen::ReadFromXMLSOM (Mac, MMOBUGS EQClasses.h:3345): CParamControl's part (0x005bad10), the four style flags
// (CXMLSOMDocumentBase::GetValue 0x0058c990), Pieces (ScreenPiece object ids: CXMLSOMDocument::GetValueObjectId 0x005c5150);
// returns true


#pragma optimize("t", on)

#include "CXStr.h"



bool CParamScreen::ReadFromXMLSOM(CXMLSOMDocument& xmlDocument)   // 0x005c0c10
{
    CParamControl::ReadFromXMLSOM(xmlDocument); // 0x005bad10
    xmlDocument.GetValue(CXStr("Style_Titlebar"), Style_Titlebar);   // 0x0058c990; 0x0062c09c
    xmlDocument.GetValue(CXStr("Style_Closebox"), Style_Closebox);   // 0x0058c990; 0x0062c08c
    xmlDocument.GetValue(CXStr("Style_Minimizebox"), Style_Minimizebox);   // 0x0058c990; 0x0062c078
    xmlDocument.GetValue(CXStr("Style_Sizable"), Style_Sizable);   // 0x0058c990; 0x0062c068
    xmlDocument.GetValueObjectId(CXStr("Pieces"), CXStr("ScreenPiece"), *(ArrayClass2<unsigned int>*)&Pieces);   // 0x005c5150; 0x0062bfec; 0x0062b9b0
    return true;
}
