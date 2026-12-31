#include "EqSoundManager.h"
#include "Packets.h"   // the message records this file sends
#include "rdplib.h"   // g_world / g_rdp (rdplib's globals block)
#include "CButtonWnd.h"
#include "COptionsWnd.h"
#include "CSliderWnd.h"
#include "CLabel.h"
#include "CListWnd.h"
#include "CComboWnd.h"
#include "EQ_PC.h"
#include "EQPlayer.h"
extern int g_0x00798ad0; // AnonBoolean
extern int g_0x00798ad8; // textureQuality
extern int g_0x00798adc; // mipmap flag
extern int g_0x00798b1c; // fast item destroy flag
extern int g_0x00799784; // campExitCode
#include "CLoadskinWnd.h"
// 0x0042b532 COptionsWnd_GeneralPageWndNotification
#include "Interlocked.h"

#include "EQMisc.h"   // g_MusicVolume, g_SoundVolume
extern "C" int g_0x00798afc;      // wave volume raw
extern "C" int g_0x00798b00;      // music volume raw
extern "C" int g_0x00798b04;      // effects volume raw
extern "C" int g_0x007952fc;   // g_world (rdplib.h; its globals block says why the type stays)
#include "CEverQuest.h"

extern "C" void send_message(int world, int op, int buf, int len, int flag);  // 0x0054e51a; send_message
extern "C" void do_fastdrop(EQPlayer* self, char* text);  // 0x004f9222; fastdrop

#include "CXStr.h"


#include "StringTable.h"




#include "CDisplay.h"






#define VF virtual void
#undef VF


int COptionsWnd::GeneralPageWndNotification(CXWnd* wnd, unsigned int notif, void* data)   // 0x0042b532
{
    if (notif == 1) {
        if (wnd == FastItemDestroyCheckbox) {
            if (FastItemDestroyCheckbox->Checked != 0) {
                g_FastItemDestroy = 1;   // 0x00798b1c
                g_pEverQuest->dsp_chat( // 0x00537f99
                    g_pStringTable->getString(STR_FAST_ITEM_DESTROY_IS_ON, 0), 0xf, 1); // 0x007f9490; 0x00550efe
            } else {
                g_FastItemDestroy = 0;   // 0x00798b1c
                g_pEverQuest->dsp_chat( // 0x00537f99
                    g_pStringTable->getString(STR_FAST_ITEM_DESTROY_IS_OFF, 0), 0xf, 1); // 0x007f9490; 0x00550efe
            }
        }
        else if (wnd == GuildInvitesCheckbox) {
            g_GuildInvites = (GuildInvitesCheckbox->Checked != 0);   // 0x00798adc
        }
        else if (wnd == LootAutosplitCheckbox) {
            if (LootAutosplitCheckbox->Checked != 0)
                g_pCharInfo->IsAutoSplitEnabled = 1;
            else
                g_pCharInfo->IsAutoSplitEnabled = 0;
            if (g_pCharInfo->IsAutoSplitEnabled != 0)
                g_pEverQuest->dsp_chat( // 0x00537f99
                    g_pStringTable->getString(STR_YOU_WILL_NOW_AUTOMATICALLY_SPLIT_MONEY_OPTION, 0), 0x111, 1); // 0x007f9490; 0x00550efe
            else
                g_pEverQuest->dsp_chat( // 0x00537f99
                    g_pStringTable->getString(STR_YOU_WILL_NO_LONGER_SPLIT_MONEY_OPTION, 0), 0x111, 1); // 0x007f9490; 0x00550efe
            g_pEverQuest->ToggleAutoSplit(); // 0x005376af
        }
        else if (wnd == AnonymousCheckbox) {
            if (AnonymousCheckbox->Checked != 0) {
                g_AnonymousState += 1;   // 0x00798ad0
                g_pEverQuest->dsp_chat( // 0x00537f99
                    g_pStringTable->getString(STR_YOU_ARE_NOW_ANONYMOUS_OPTION, 0), 0x111, 1); // 0x007f9490; 0x00550efe
            } else {
                g_AnonymousState -= 1;   // 0x00798ad0
                g_pEverQuest->dsp_chat( // 0x00537f99
                    g_pStringTable->getString(STR_YOU_ARE_NO_LONGER_ANONYMOUS_OPTION, 0), 0x111, 1); // 0x007f9490; 0x00550efe
            }
            g_pSelf->AnonymousState = g_AnonymousState;   // 0x00798ad0
            spawnAppearance pkt;   // message 0x40F5
            pkt.type = 0x15;
            pkt.spawn_id = (short)g_pSelf->SpawnId;
            pkt.value = g_pSelf->AnonymousState;
            send_message((int)&g_world, OP_SpawnAppearance, (int)&pkt, sizeof(pkt), 1);   // 0x0054e51a
            g_pCharInfo->AnonymousState = (char)g_pSelf->AnonymousState;
            g_0x00799784 = 5;
            g_pEverQuest->SavePC(0, 1, 0x12); // 0x00535eca
        }
        else if (wnd == RoleplayingCheckbox) {
            if (RoleplayingCheckbox->Checked != 0) {
                g_AnonymousState += 2;   // 0x00798ad0
                g_pEverQuest->dsp_chat( // 0x00537f99
                    g_pStringTable->getString(STR_YOU_ARE_NOW_ROLEPLAYING, 0), 0x111, 1); // 0x007f9490; 0x00550efe
            } else {
                g_AnonymousState -= 2;   // 0x00798ad0
                g_pEverQuest->dsp_chat( // 0x00537f99
                    g_pStringTable->getString(STR_YOU_ARE_NO_LONGER_ROLEPLAYING, 0), 0x111, 1); // 0x007f9490; 0x00550efe
            }
            g_pSelf->AnonymousState = g_AnonymousState;   // 0x00798ad0
            spawnAppearance pkt;   // message 0x40F5
            pkt.type = 0x15;
            pkt.spawn_id = (short)g_pSelf->SpawnId;
            pkt.value = g_pSelf->AnonymousState;
            send_message((int)&g_world, OP_SpawnAppearance, (int)&pkt, sizeof(pkt), 1);   // 0x0054e51a
            g_pCharInfo->AnonymousState = (char)g_pSelf->AnonymousState;
            g_0x00799784 = 5;
            g_pEverQuest->SavePC(0, 1, 10); // 0x00535eca
            g_pDisplay->SetNameSpriteTint(g_pSelf); // 0x004b114d
        }
        else if (wnd == LoadSkinButton) {
            g_pLoadskinWnd->Activate();   // 0x0063d60c; 0x0042600d
        }
        else if (wnd == PlayerTradeCombobox) {
            if ((int)data == 0)
                g_PlayerTrade = 2;   // 0x00798ad8
            else if ((int)data == 1)
                g_PlayerTrade = 1;   // 0x00798ad8
            else if ((int)data == 2)
                g_PlayerTrade = 0;   // 0x00798ad8
        }
        else if (wnd == ItemDroppingCombobox) {
            if ((int)data == 0)
                do_fastdrop(g_pSelf, g_pStringTable->getString(STR_OFF, 0)); // 0x004f9222; 0x007f9490; 0x00550efe
            else if ((int)data == 1)
                do_fastdrop(g_pSelf, g_pStringTable->getString(STR_ON, 0)); // 0x004f9222; 0x007f9490; 0x00550efe
            else
                do_fastdrop(g_pSelf, g_pStringTable->getString(STR_NEVER, 0)); // 0x004f9222; 0x007f9490; 0x00550efe
        }
    }
    else if (notif == 0xd) {
        if (wnd == SoundRealismSlider) {
            int pct = (int)data * 100 / 20;
            CXStr temp;
            ((CXStr*)(&temp))->PrintString("%d %c", pct, 0x25); // 0x00578110; 0x005fdc6c
            if ((int)SoundRealismValueLabel)
                SoundRealismValueLabel->SetWindowTextA(temp);
            g_SoundRealism = (int)data;   // 0x00798b04
            g_pEqSoundManager->SetEffectsLevel((float)pct * 0.01f); // 0x004d6071
        }
        else if (wnd == MusicVolumeSlider) {
            int pct = (int)data * 100 / 20;
            CXStr temp;
            ((CXStr*)(&temp))->PrintString("%d %c", pct, 0x25); // 0x00578110; 0x005fdc6c
            if ((int)MusicVolumeValueLabel)
                MusicVolumeValueLabel->SetWindowTextA(temp);
            g_MusicVolume = (int)data;   // 0x00798afc
            g_pEqSoundManager->SetMusicVolume((float)pct * 0.01f); // 0x004d60cc
        }
        else if (wnd == SoundVolumeSlider) {
            int pct = (int)data * 100 / 20;
            CXStr temp;
            ((CXStr*)(&temp))->PrintString("%d %c", pct, 0x25); // 0x00578110; 0x005fdc6c
            if ((int)SoundVolumeValueLabel)
                SoundVolumeValueLabel->SetWindowTextA(temp);
            g_SoundVolume = (int)data;   // 0x00798b00
            g_pEqSoundManager->SetWaveVolume((float)pct * 0.01f); // 0x004d60a9
        }
    }
    g_pEverQuest->saveOptions(); // 0x0053698a
    return 0;
}
