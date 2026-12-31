extern int g_0x00798c1c;
// 0x0042a897 COptionsWnd_SyncChatPage
// Hybrid: named flagPtr++ (EDI) + counter i for btn indexing (EBX) prevents strength reduction
extern "C" int g_0x00798bf4;
#include "COptionsWnd.h"
#include "CComboWnd.h"
#include "CButtonWnd.h"
#include "EQMisc.h"   // g_filter_guild_chat
void COptionsWnd::SyncChatPage()   // 0x0042a897
{
    int* flagPtr = &g_filter_guild_chat;
    int i = 0;
    do {
        CButtonWnd* btn = Chat[i];
        if (btn) {
            btn->SetCheck(*flagPtr != 0); // 0x00595790
        }
        flagPtr++;
        i++;
    } while ((int)flagPtr < (int)&g_0x00798c1c);

    int* widget;
    widget = (int*)DamageShields;
    if (widget) ((CButtonWnd*)widget)->SetCheck(g_filter_dmgshields == 0); // 0x00595790
    widget = (int*)NPCSpells;
    if (widget) ((CButtonWnd*)widget)->SetCheck(g_filter_npcspells == 0); // 0x00595790
    widget = (int*)PCSpellsComboBox;
    if (widget) ((CComboWnd*)widget)->SetChoice(g_filter_pcspells); // 0x005a1860
    widget = (int*)BardSongsComboBox;
    if (widget) ((CComboWnd*)widget)->SetChoice(g_filter_bardsongs); // 0x005a1860
    widget = (int*)CriticalSpellsComboBox;
    if (widget) ((CComboWnd*)widget)->SetChoice(g_filter_criticalspells); // 0x005a1860
    widget = (int*)CriticalMeleeComboBox;
    if (widget) ((CComboWnd*)widget)->SetChoice(g_filter_criticalmelee); // 0x005a1860
}
