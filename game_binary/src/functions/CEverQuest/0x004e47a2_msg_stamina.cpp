#include "EQ_PC.h"
#include "Packets.h"   // Stamina_Struct, message 0x4157

// 0x004e47a2 msg_stamina

#include "EQ_Main.h"



void __cdecl msg_stamina(const Stamina_Struct* pkt)   // 0x004e47a2
{
    if (!g_pCharInfo) return;
    g_pCharInfo->Hunger = (int)pkt->food;
    g_pCharInfo->Thirst = (int)pkt->water;
    g_pCharInfo->SetFatigue((int)pkt->fatigue); // 0x004d06c8
    int cap = 0x7d00;
    if (pkt->food > (short)cap)
        g_pCharInfo->Hunger = cap;
    if (pkt->water > (short)cap)
        g_pCharInfo->Thirst = cap;
    if (pkt->food < 0)
        g_pCharInfo->Hunger = 0;
    if (pkt->water < 0)
        g_pCharInfo->Thirst = 0;
    if (g_pEQMain)
        g_pEQMain->NeedsRedraw = 1;
}
