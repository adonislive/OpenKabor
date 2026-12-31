// CParseTokensXML::SetError (0x005ac450) -- flags the error and appends "[Line:%d Source:%s] <message>" to the error text (the line from
// the tokenizer, the file from GetCurFile 0x005ac550)
// (Mac, MMOBUGS EQClasses.h:3644 void __cdecl SetError(const char*, ...))
#include <stdio.h>  // vsprintf (the real C runtime header)
#include <stdarg.h>  // va_list, va_start (the real C runtime header)
#include "CParseTokensXML.h"
#pragma optimize("t", on)

void __cdecl CParseTokensXML::SetError(const char* fmt, ...)   // 0x005ac450
{
    char buffer[512];
    if (!HasError) {
        HasError = 1;
    }
    va_list args;
    va_start(args, fmt);
    vsprintf(buffer, fmt, args);  // 0x005ca003
    CXStr temp1;
    int lineNum;
    temp1.PrintString("[Line:%d Source:%s] %s",   // 0x0062ae78
                 (lineNum = Tokenizer->Line + 1),
                 GetCurFile().operator char*(), buffer);   // 0x005ac550; 0x00577e80; 0x00578110
    ErrorMsg += temp1;                                    // 0x005770d0
}
#pragma optimize("", on)
