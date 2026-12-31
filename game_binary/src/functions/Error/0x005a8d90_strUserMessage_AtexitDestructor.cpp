// 0x005a8d90 strUserMessage_AtexitDestructor: frees g_strUserMessage's text (0x0080a0d0)
#include "CXStr.h"
#pragma optimize("t", on)   // eqgame compiled this function /Ot (16-byte aligned, 0x90-padded)
extern "C" CXStr g_strUserMessage;   // 0x0080a0d0
void strUserMessage_AtexitDestructor() {   // 0x005a8d90
    g_strUserMessage.~CXStr();   // 0x0080a0d0; CXStr's destructor, inlined (its out-of-line copy 0x00402247; FreeRep 0x00575dc0)
}
