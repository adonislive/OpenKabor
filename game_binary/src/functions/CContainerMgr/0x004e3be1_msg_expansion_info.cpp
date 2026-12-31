#include "Packets.h"   // ExpansionInfo_Struct, message 0x41D8
#include "EQMisc.h"   // gPlanesOfPowerEnabled, gLuclinEnabled, gKunarkEnabled, gVeliousEnabled
extern int g_0x007cf1e8; // best guess: g_buffsNeedRefresh
extern int g_0x007cf1ec; // best guess: g_spellsNeedRefresh
extern int g_0x007cf1f0; // best guess: g_skillsNeedRefresh
extern int g_0x007cf1f4; // best guess: g_inventoryNeedRefresh
extern int g_0x007cf1f8; // best guess: g_damageDisplayTimer
extern int g_0x007d01e0; // best guess: g_chatColorScheme

// 0x004e3be1 msg_expansion_info

extern "C" void __cdecl msg_expansion_info(const ExpansionInfo_Struct* msg)   // 0x004e3be1; message 0x41D8
{
    int v;
    int* pv = &v;  // address taken
    unsigned int m;
    unsigned int* pm = &m;
    v = (int)(char)msg->Expansions;
    gKunarkEnabled = *pv & 1;   // 0x007cf1e8
    v = (int)(char)msg->Expansions;
    m = *pv & 2;
    gVeliousEnabled = *pm >> 1;   // 0x007cf1ec
    v = (int)(char)msg->Expansions;
    m = *pv & 4;
    gLuclinEnabled = *pm >> 2;   // 0x007cf1f0
    v = (int)(char)msg->Expansions;
    m = *pv & 8;
    gPlanesOfPowerEnabled = *pm >> 3;   // 0x007cf1f4
    v = (int)(char)msg->Expansions;
    g_0x007d01e0 = 0;
    m = *pv & 0x10;
    g_0x007cf1f8 = *pm >> 4;
}
