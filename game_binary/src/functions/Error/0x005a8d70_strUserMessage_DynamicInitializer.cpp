#include "CXStr.h"
#pragma optimize("t", on)   // eqgame compiled this function /Ot (16-byte aligned, 0x90-padded)

// 0x005a8d70 strUserMessage_DynamicInitializer: g_strUserMessage (0x0080a0d0) starts empty
extern "C" CXStr g_strUserMessage;   // 0x0080a0d0
void __cdecl strUserMessage_DynamicInitializer(void) {   // 0x005a8d70
    g_strUserMessage.rep = 0;   // 0x0080a0d0
}
