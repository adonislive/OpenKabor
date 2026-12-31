extern "C" unsigned char g_0x00809ff0[];   // container of the data around 0x00809ff0
#pragma optimize("t", on)   // eqgame compiled this function /Ot (16-byte aligned, 0x90-padded)
#include "CDIMap.h"   // CEditWnd::m_mapKeys's class (CDIMap::CDIMap 0x005c35f0)

// 0x005a1e90 CEditWnd_m_mapKeys_DynamicInitializer: constructs CEditWnd::m_mapKeys (0x00809ff1) with CDIMap::CDIMap 0x005c35f0, which loads keyboard.txt


extern "C" void __cdecl CEditWnd_m_mapKeys_DynamicInitializer() {   // 0x005a1e90
    // Left on purpose: 0x00809ff1 is a one-byte static object (an empty class) with no symbol of its own, byte 1 of the zero-fill g_0x00809ff0 (CComboWnd_data.cpp); byte 0 is its one-time guard. Its initializer 0x005c35f0 loads keyboard.txt and CEditWnd::HandleKeyboardMsg 0x005a3010 calls the key-to-character lookup 0x005c36d0 on it. MMOBUGS and Mac name it CEditWnd::m_mapKeys, a static CDIMap (EQClasses.h:1643; __ZN8CEditWnd9m_mapKeysE).
    ((CDIMap*)((unsigned char*)&g_0x00809ff0 + 0x1))->CDIMap::CDIMap();   // 0x005c35f0; 0x00809ff1
}
