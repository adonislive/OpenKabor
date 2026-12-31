// CXMLSOMParser::ParseFile (0x005ad590) -- loads (StartFileBased 0x005ad3c0) and parses (ParseDocument 0x005acec0) the file; else
// prints "FINAL <error>" (ChatPrintf 0x0052440d) and returns false
// (Mac, MMOBUGS EQClasses.h:4993 bool ParseFile(CXStr))
int __cdecl ChatPrintf(const char* fmt, ...);   // definer's C++ declaration // 0x0052440d
#include "CXMLSOMParser.h"
#pragma optimize("t", on)

bool CXMLSOMParser::ParseFile(CXStr xmlFilePath)   // 0x005ad590
{
    if (StartFileBased(xmlFilePath) && ParseDocument())   // 0x005ad3c0; 0x005acec0
        return 1;
    ChatPrintf("FINAL %s\n", ErrorMsg.operator char*());   // 0x0052440d; 0x00577e80; 0x0062b8a4
    return 0;
}
#pragma optimize("", on)
