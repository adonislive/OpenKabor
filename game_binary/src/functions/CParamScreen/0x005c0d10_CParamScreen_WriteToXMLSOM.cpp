class CXMLSOMDocument;   // the virtual document parameter (CXMLData.h)
#include "CParamScreen.h"
#include "CParamControl.h"

#include "CXMLSOMDocument.h"
// 0x005c0d10 CParamScreen::WriteToXMLSOM (Mac, MMOBUGS EQClasses.h:3346): CParamControl's part (0x005bae30), the four style flags
// (CXMLSOMDocumentBase::SetValue 0x0058d370), Pieces (ScreenPiece object ids: CXMLSOMDocument::SetValueObjectId 0x005c5720);
// returns true


#pragma optimize("t", on)

#include "CXStr.h"



bool CParamScreen::WriteToXMLSOM(CXMLSOMDocument& xmlDocument)   // 0x005c0d10
{
    CParamControl::WriteToXMLSOM(xmlDocument); // 0x005bae30
    xmlDocument.SetValue(CXStr("Style_Titlebar"), Style_Titlebar); // 0x0058d370; 0x0062c09c
    xmlDocument.SetValue(CXStr("Style_Closebox"), Style_Closebox); // 0x0058d370; 0x0062c08c
    xmlDocument.SetValue(CXStr("Style_Minimizebox"), Style_Minimizebox); // 0x0058d370; 0x0062c078
    xmlDocument.SetValue(CXStr("Style_Sizable"), Style_Sizable); // 0x0058d370; 0x0062c068
    xmlDocument.SetValueObjectId(CXStr("Pieces"), CXStr("ScreenPiece"), *(ArrayClass2<unsigned int>*)&Pieces);   // 0x005c5720; 0x0062bfec; 0x0062b9b0
    return true;
}
#pragma optimize("", on)
