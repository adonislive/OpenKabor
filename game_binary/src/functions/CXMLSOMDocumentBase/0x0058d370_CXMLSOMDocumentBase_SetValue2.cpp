#include "CXMLSOMDocumentBase.h"
// 0x0058d370 CXMLSOMDocumentBase::SetValue (Mac, MMOBUGS bool SetValue(CXStr, bool)): "true" or "false", then SetValue(CXStr, CXStr)
// 0x0058d0e0; the function tu_context_0058d370 plays the earlier function of the same source file (see SetValue 0x0058d2b0)
#include "Interlocked.h"
#pragma optimize("t", on)
extern "C" const char strings_False[];   // 0x005fb6e8
#include "CXStr.h"
#pragma inline_depth(0)
void tu_context_0058d370(const CXStr& a) { CXStr b(a); }    // earlier function of the same source file (see 0x0058d2b0)
#pragma inline_depth()
bool CXMLSOMDocumentBase::SetValue(CXStr propertyName, bool boolValue)   // 0x0058d370
{
    CXStr value;
    if (boolValue)
        value = "true";   // 0x005fb6d0
    else
        value = (const char*)strings_False;   // 0x005fb6e8
    return SetValue(propertyName, value);   // 0x0058d0e0
}
#pragma optimize("", on)
