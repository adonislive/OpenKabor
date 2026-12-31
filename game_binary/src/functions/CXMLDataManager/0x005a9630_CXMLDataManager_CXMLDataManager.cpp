#include "CXStr.h"   // first, before any optimize pragma: CXStr's out-of-line ~CXStr / copy ctor take the binary's /Os forms (CXStr checklist item 15)
// CXMLDataManager::CXMLDataManager (0x005a9630) -- its members' inline ctors (the item hash's: 16384 bins)
// (Mac, MMOBUGS EQClasses.h:4773 CXMLDataManager())
#pragma optimize("t", on)
#include "CXMLDataManager.h"
// the two element dtors inline here (the original's pick-any dtors), so the out-of-line
// ~CXMLDataManager 0x00596d80 this file emits gets their states under the arrays' delete[] (copies: compiler_generated.txt)
// 0x0059d1e0 = ??1CXMLEnumInfo@@QAE@XZ (an out-of-line copy is emitted here too)
inline CXMLEnumInfo::~CXMLEnumInfo()   // 0x0059d1e0
{
}
// 0x0059d280 = ??1CXMLDataClass@@QAE@XZ (an out-of-line copy is emitted here too)
inline CXMLDataClass::~CXMLDataClass()   // 0x0059d280
{
}

CXMLDataManager::CXMLDataManager()   // 0x005a9630
{
}
