#include "CXStr.h"
extern "C" CXStr g_UTF16Prefix[];   // 0x00809d80

// 0x0059cbb0 UTF16Prefix_DynamicInitializer: constructs g_UTF16Prefix (0x00809d80; Mac's c_strUTF16Tag) from the string UTF16:
void __cdecl UTF16Prefix_DynamicInitializer() {   // 0x0059cbb0
    (g_UTF16Prefix)->CXStr::CXStr("UTF16:"); // 0x00575f30; 0x0062b4c0; 0x00809d80
}
