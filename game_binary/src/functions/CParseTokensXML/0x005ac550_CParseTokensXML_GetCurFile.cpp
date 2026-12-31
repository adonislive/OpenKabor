// CParseTokensXML::GetCurFile (0x005ac550) -- the current file's name (a copy)
// (MMOBUGS EQClasses.h:3643 CXStr GetCurFile())
#pragma optimize("t", on)
#include "CParseTokensXML.h"

CXStr CParseTokensXML::GetCurFile()   // 0x005ac550
{
    return CurFile;
}
