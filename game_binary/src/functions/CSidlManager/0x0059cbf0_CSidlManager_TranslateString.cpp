// CSidlManager::TranslateString (0x0059cbf0) -- a string marked by the UTF-16 prefix turned from its 4-digit hex codes into
// characters; others unchanged
#include <stdlib.h>  // strtol (the real C runtime header)
// A static member (Mac, MMOBUGS EQClasses.cpp:8767). The prefix is g_UTF16Prefix (0x00809d80; Mac's c_strUTF16Tag), the
// string UTF16: that UTF16Prefix_DynamicInitializer 0x0059cbb0 builds.
#include "Interlocked.h"




#include "CXStr.h"
#include "CSidlManager.h"
#pragma optimize("t", on)
struct CXStr_t_59cbf0 { int* rep; int GetLength() { return rep ? rep[2] : 0; } void Empty() { if (rep) ((CXStr*)this)->FreeRep((int)(rep)); rep = 0; } };   // this file's inline accessors

extern "C" CXStr g_UTF16Prefix;   // 0x00809d80; the prefix (Mac's c_strUTF16Tag)

CXStr __cdecl CSidlManager::TranslateString(CXStr inputString)   // 0x0059cbf0
{
    int zero = 0;
    CXStr result;
    CXStr tempString = inputString.Left( ((CXStr_t_59cbf0*)&g_UTF16Prefix)->GetLength() );   // 0x00809d80
    tempString.SetUpperCase();
    if (tempString.operator==(g_UTF16Prefix) != 0) {   // 0x00809d80
        tempString = ( inputString.Mid(((CXStr_t_59cbf0*)&g_UTF16Prefix)->GetLength(), -1) );   // 0x00809d80
        int charCount = ((CXStr_t_59cbf0*)&tempString)->GetLength() / 4;
        ((CXStr_t_59cbf0*)&result)->Empty();
        while (charCount > 0) {
            CXStr hexPrefix("0X");   // 0x0062b4c8
            hexPrefix += ( tempString.Left(4) );
            unsigned int flags;
            result.operator+=((unsigned short)( ((int)strtol( hexPrefix.operator char*(), (char **)(&flags), 0 )) ));  // 0x005cb77e
            tempString = ( tempString.Mid(4, -1) );
            charCount--;
        }
        result.operator+=((unsigned short)(0));
        result.operator+=((unsigned short)(0));
    } else {
        result = inputString;
    }
    return result;
}

// Link-steering items, NOT recovered source: an identical-code twin of ??1ArrayClass2<CXMLEnumInfo> (0x0059ce30) under a name
// of its own, after this file's main, so the identical-code fold can keep that copy here (a coin, judged in the re-tune); kept
// alive by link.py's twin keep-alive list; the pointer only makes this object emit the twin (/OPT:REF drops it)
struct tu_context_0059cbf0_1 : ArrayClass2<CXMLEnumInfo> { void key() { Reset(); } };
__declspec(selectany) void (tu_context_0059cbf0_1::*tu_context_0059cbf0_1_ref)() = &tu_context_0059cbf0_1::key;
