// CXMLParamManager::~CXMLParamManager (0x00596c10) -- the base's inline dtor (its own vtable store is dead)
// (Mac, MMOBUGS EQClasses.h:4827 virtual ~CXMLParamManager())
// (kept-copy check): the class header now comes AFTER the optimize pragma, as in the producers 0x005a9630 /
// 0x005aac10 / 0x005ab120, so the out-of-line copies this file emits (??1CXMLDataPtr, ??_ECXMLDataClass,
// ??_GCXMLDataManager, the HashCXStrElement dtors) take the binary's "t" forms; CXStr.h first, before the pragma, as in
// 0x005a9630. (Was: #include "CXMLParamManager.h" before #pragma optimize("t", on).)
#include "CXStr.h"
#pragma optimize("t", on)
#include "CXMLParamManager.h"
// the two element dtors inline here, as in 0x005a9630, so the arrays' delete[] in
// the inlined ~CXMLDataManager gets their unwind states (original FuncInfo 0x005f5480: maxState 6; declared-only: 3)
// 0x0059d1e0 = ??1CXMLEnumInfo@@QAE@XZ
inline CXMLEnumInfo::~CXMLEnumInfo()   // 0x0059d1e0
{
}
// 0x0059d280 = ??1CXMLDataClass@@QAE@XZ
inline CXMLDataClass::~CXMLDataClass()   // 0x0059d280
{
}

CXMLParamManager::~CXMLParamManager()   // 0x00596c10
{
}
