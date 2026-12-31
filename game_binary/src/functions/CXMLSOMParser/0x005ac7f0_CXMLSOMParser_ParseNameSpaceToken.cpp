// CXMLSOMParser::ParseNameSpaceToken (0x005ac7f0) -- the name, with ":<name>" when a namespace follows
// (Mac, MMOBUGS EQClasses.h:4997 bool ParseNameSpaceToken(CXStr&))
#pragma optimize("t", on)
#include "CXMLSOMParser.h"

bool CXMLSOMParser::ParseNameSpaceToken(CXStr& outName)   // 0x005ac7f0
{
    outName = Tokenizer->TokenText;                       // 0x00576140
    if (HasError == 0) {
        Tokenizer->NextToken();                           // 0x005abe50
    }
    if (Tokenizer->TokenType == 8) {
        Accept((ETokTypeXML)9);                           // 0x005ac590
        outName += (char)0x3a;                            // 0x00577430
        outName += Tokenizer->TokenText;                  // 0x005770d0
        return HasError == 0;
    }
    Tokenizer->HasPushback = 1;
    return HasError == 0;
}
