
// 0x005b2940 CParamSize::GetStreamSize (Mac, MMOBUGS EQClasses.h:3395): CXMLData's stream size (CXMLData::GetStreamSize 0x005c1a50) plus 8
// for CX, CY. CParamPoint::GetStreamSize 0x005b2940 (Mac, MMOBUGS EQClasses.h:3316) is the same code, folded (below)
#include "CXMLData.h"
#pragma optimize("t", on)   // eqgame compiled this function /Ot (16-byte aligned, 0x90-padded)
#include "CParamSize.h"
// 0x005b2940
int CParamSize::GetStreamSize() { return CXMLData::GetStreamSize() + 8; } // 0x005c1a50

#include "CParamPoint.h"
int CParamPoint::GetStreamSize() { return CXMLData::GetStreamSize() + 8; }   // CParamPoint vtable 0x005eb094 slot 1 = 0x005b2940: the same code, folded (compiler_generated.txt fold line); CXMLData::GetStreamSize 0x005c1a50
