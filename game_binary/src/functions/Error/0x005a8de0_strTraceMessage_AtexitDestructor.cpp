// 0x005a8de0 strTraceMessage_AtexitDestructor: frees g_strTraceMessage's text (0x0080a0cc)
#include "CXStr.h"
#pragma optimize("t", on)   // eqgame compiled this function /Ot (16-byte aligned, 0x90-padded)
extern "C" CXStr g_strTraceMessage;   // 0x0080a0cc
void strTraceMessage_AtexitDestructor() {   // 0x005a8de0
    g_strTraceMessage.~CXStr();   // 0x0080a0cc; CXStr's destructor, inlined (its out-of-line copy 0x00402247; FreeRep 0x00575dc0)
}
