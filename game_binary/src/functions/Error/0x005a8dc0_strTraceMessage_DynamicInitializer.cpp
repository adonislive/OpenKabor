#include "CXStr.h"
#pragma optimize("t", on)   // eqgame compiled this function /Ot (16-byte aligned, 0x90-padded)

// 0x005a8dc0 strTraceMessage_DynamicInitializer: g_strTraceMessage (0x0080a0cc) starts empty
extern "C" CXStr g_strTraceMessage;   // 0x0080a0cc
void __cdecl strTraceMessage_DynamicInitializer(void) {   // 0x005a8dc0
    g_strTraceMessage.rep = 0;   // 0x0080a0cc
}
