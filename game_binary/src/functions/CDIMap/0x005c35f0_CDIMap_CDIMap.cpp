#pragma optimize("t", on)   // eqgame compiled this function /Ot (16-byte aligned, 0x90-padded)

// 0x005c35f0 CDIMap::CDIMap (MMOBUGS EQClasses.h:1423, Mac): loads the key tables from keyboard.txt (LoadMappingFromFile 0x005c3610);
// CEditWnd's static initializer 0x005a1e90 builds CEditWnd::m_mapKeys 0x00809ff1 with it

#include "CDIMap.h"

CDIMap::CDIMap()   // 0x005c35f0
{
    LoadMappingFromFile("keyboard.txt");   // 0x005c3610; 0x0062c370
}
