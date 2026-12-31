// CXMLEnumInfo::CXMLEnumInfo (0x005ab3b0) -- its members' inline ctors
// (MMOBUGS EQClasses.h:4817 CXMLEnumInfo())
#pragma optimize("t", on)
#include "CXMLEnumInfo.h"

CXMLEnumInfo::CXMLEnumInfo()   // 0x005ab3b0
{
}
// Link-steering item, NOT recovered source: eqgame's run after this main holds
// ??_ECXMLDataClass. Never called (/OPT:REF drops it); at inline_depth(0) under "t" its delete[] calls the ??_E.
#include "CXMLDataClass.h"
#pragma inline_depth(0)
void tu_context_005ab3b0_1(CXMLDataClass* p) { delete[] p; }   // Link-steering item, NOT recovered source
#pragma inline_depth()
