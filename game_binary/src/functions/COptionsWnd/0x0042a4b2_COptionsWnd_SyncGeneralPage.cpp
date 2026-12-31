#include "COptionsWnd.h"
#include "EQ_PC.h"
extern int g_0x00798ad0; // best guess: AnonBoolean
extern int g_0x00798ad8; // best guess: g_textureQuality
extern int g_0x00798adc; // best guess: g_useMipMapping
extern int g_0x00798b1c; // best guess: g_usePixelShaders
extern "C" int g_0x00798b04;
extern "C" int g_0x00798afc;
extern "C" int g_0x00798b00;



#include "CComboWnd.h"
#include "CButtonWnd.h"
#include "CSliderWnd.h"
#include "EQMisc.h"   // g_FastDrop
void COptionsWnd::SyncGeneralPage()   // 0x0042a4b2
{
    if (FastItemDestroyCheckbox) FastItemDestroyCheckbox->SetCheck(g_FastItemDestroy == 1); // 0x00798b1c; 0x00595790
    if (GuildInvitesCheckbox) GuildInvitesCheckbox->SetCheck(g_GuildInvites == 1); // 0x00798adc; 0x00595790
    if (LootAutosplitCheckbox) LootAutosplitCheckbox->SetCheck(g_pCharInfo->IsAutoSplitEnabled == 1); // 0x00595790
    if (AnonymousCheckbox) AnonymousCheckbox->SetCheck((g_AnonymousState == 1 || g_AnonymousState == 3) ? 1 : 0); // 0x00798ad0; 0x00595790
    if (RoleplayingCheckbox) RoleplayingCheckbox->SetCheck((g_AnonymousState == 2 || g_AnonymousState == 3) ? 1 : 0); // 0x00798ad0; 0x00595790
    if (PlayerTradeCombobox) {
        switch (g_PlayerTrade) {   // 0x00798ad8
        case 0: PlayerTradeCombobox->SetChoice(2); break; // 0x005a1860
        case 1: PlayerTradeCombobox->SetChoice(1); break; // 0x005a1860
        case 2: PlayerTradeCombobox->SetChoice(0); break; // 0x005a1860
        default: PlayerTradeCombobox->SetChoice(0); break; // 0x005a1860
        }
    }
    if (ItemDroppingCombobox) {
        if (g_FastDrop != -1) {
            if (g_FastDrop == 0) ItemDroppingCombobox->SetChoice(0); // 0x005a1860
            else if (g_FastDrop == 1) ItemDroppingCombobox->SetChoice(1); // 0x005a1860
            else ItemDroppingCombobox->SetChoice(0); // 0x005a1860
        } else {
            ItemDroppingCombobox->SetChoice(2); // 0x005a1860
        }
    }
    if (SoundRealismSlider) SoundRealismSlider->SetValue(g_SoundRealism); // 0x00798b04; 0x005a6c70
    if (MusicVolumeSlider) MusicVolumeSlider->SetValue(g_MusicVolume); // 0x00798afc; 0x005a6c70
    if (SoundVolumeSlider) SoundVolumeSlider->SetValue(g_SoundVolume); // 0x00798b00; 0x005a6c70
}
