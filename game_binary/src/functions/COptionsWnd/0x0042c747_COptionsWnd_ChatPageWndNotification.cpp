#include "CButtonWnd.h"
#include "COptionsWnd.h"
// 0x0042c747 COptionsWnd_ChatPageWndNotification
extern "C" int g_0x00798bf4[10];   // g_ChatFilters (EQMisc.h)
#include "CEverQuest.h"
#include "EQMisc.h"   // g_filter_guild_chat
#pragma optimize("y", off)
int COptionsWnd::ChatPageWndNotification(CXWnd* wnd, unsigned int notif, void* data)   // 0x0042c747
{
    char changed = 0;
    if (notif != 1)
        goto done;
    {
        int i = 0;
        do {
            CButtonWnd* w = Chat[i];
            if (wnd == w) {
                g_ChatFilters[i] = w->Checked;
                changed = 1;
            }
            i++;
        } while (i < 10);
    }
    if (wnd == DamageShields) {
        g_filter_dmgshields = DamageShields->Checked == 0;
        goto save;
    }
    if (wnd == NPCSpells) {
        g_filter_npcspells = NPCSpells->Checked == 0;
    }
    else if (wnd == PCSpellsComboBox) {
        if ((int)data >= 0 && (int)data < 3) {
            g_filter_pcspells = (int)data;
            goto set_changed;
        }
    }
    else if (wnd == BardSongsComboBox) {
        if ((int)data >= 0 && (int)data < 4) {
            g_filter_bardsongs = (int)data;
            goto set_changed;
        }
    }
    else if (wnd == CriticalSpellsComboBox) {
        if ((int)data >= 0 && (int)data < 3) {
            g_filter_criticalspells = (int)data;
            goto set_changed;
        }
    }
    else if (wnd == CriticalMeleeComboBox) {
        if ((int)data >= 0 && (int)data < 3) {
            g_filter_criticalmelee = (int)data;
set_changed:
            changed = 1;
        }
    }
    if (!changed)
        goto done;
save:
    g_pEverQuest->send_update_filters(); // 0x00536c36
    g_pEverQuest->saveOptions(); // 0x0053698a
    g_pEverQuest->saveOptions2(); // 0x00536b25
done:
    return 0;
}
#pragma optimize("", on)
