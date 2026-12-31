// CXMLSOMParser::ParseEndTag (0x005aca40) -- "</name>": an error (SetError 0x005ac450) when the name (ParseNameSpaceToken 0x005ac7f0) is not
// the start tag's
// (Mac, MMOBUGS EQClasses.h:4996 bool ParseEndTag(CXStr))
#include "CXMLSOMParser.h"
#pragma optimize("t", on)

bool CXMLSOMParser::ParseEndTag(CXStr startTagName)   // 0x005aca40
{
    Accept((ETokTypeXML)2);                               // 0x005ac590
    Accept((ETokTypeXML)9);                               // 0x005ac590
    CXStr endTagName;
    ParseNameSpaceToken(endTagName);                      // 0x005ac7f0
    if ((startTagName == endTagName) == 0) {              // 0x00576a70
        CParseTokXML* pd = Tokenizer;
        SetError("End tag doesn't equal start tag <%s> </%s>",   // 0x0062b83c
                 startTagName.operator char*(),
                 pd->TokenText.operator char*());         // 0x005ac450; 0x00577e80
    } else {
        Accept((ETokTypeXML)3);                           // 0x005ac590
    }
    return HasError == 0;
}
#pragma optimize("", on)
