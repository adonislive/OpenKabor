// 0x005ac5d0 CParseTokenXML_getXmlTokenName (our name; no hint names it): the name of the token type in the token-name table
// (g_0x0062b600), or "TKxmlNULL***" when it is not there; Accept 0x005ac590 puts it in its error

#include "CParseTokXML.h"   // struct TokenEntry
extern "C" TokenEntry g_0x0062b600[];   // the token-name table (CParseTokensXML_data.cpp)

#pragma optimize("t", on)

extern "C" char* __cdecl CParseTokenXML_getXmlTokenName(int tokenValue)   // 0x005ac5d0
{
    int idx = 0;
    while (g_0x0062b600[idx].name != 0) {
        if (g_0x0062b600[idx].token == tokenValue) {
            return (char*)g_0x0062b600[idx].name;
        }
        idx++;
    }
    return "TKxmlNULL***";   // 0x0062b7ec
}

#pragma optimize("", on)
