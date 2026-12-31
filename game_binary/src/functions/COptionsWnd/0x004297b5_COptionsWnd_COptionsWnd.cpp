#include "CDisplay.h"
#include <stdio.h>  // sprintf (the real C runtime header)
extern int g_0x005e60f0; // COptionsWnd vftable
#include "CSliderWnd.h"
#include "CComboWnd.h"
// 0x004297b5 COptionsWnd::COptionsWnd(CXWnd*) -- monster ctor, 3228B
// v6: like CRaidOptionsWnd. Declared-only CXStr+copyctor. v6 drops the `o` register
//     caching of nested-parent members -> reload [this+off] each call (matches original,
//     frees EDI for the persistent zero, adds the missing bytes). buf[128] frame.

class CXWnd;















#include "CXStr.h"

#include "CSidlScreenWnd.h"

#include "COptionsWnd.h"
#include "CListWnd.h"
#include "CXWndManager.h"
#include "CControlTemplate.h"

#define GCIB(obj,b)  (void*)((CSidlScreenWnd*)(obj))->GetChildItem(CXStr(b))
#define COL(p)       ((CComboWnd*)(p))->SetColors(-1, 0xffffff00, 0xff808080) // 0x005a1720
#define TICK(p,n)    ((CSliderWnd*)(p))->SetNumTicks(n) // 0x005a6cc0

// 0x004297b5 COptionsWnd::COptionsWnd
COptionsWnd::COptionsWnd(CXWnd* parent)
    : CSidlScreenWnd(parent, CXStr("OptionsWindow"), -1, 0), OptionsSubwindows(0)   // 0x005fdc5c
{   // the compiler stores the vtable (0x005e60f0) -- the hand-written store of g_0x005e60f0 that stood here is gone

    CControlTemplate* tpl = (CControlTemplate*)SidlPiece;
    if (tpl) {
        WindowStyleFlags |= (tpl->Style | 0x800);
        ResizeEdgeFlags = 0x11;
        CreateChildren();

        OptionsSubwindows = (CTabWnd*)GCIB(this, "OPTW_OptionsSubwindows");   // 0x005fdc44
        OptionsGeneralPage = (CPageWnd*)GCIB(this, "OptionsGeneralPage");   // 0x005fdc30
        if (OptionsGeneralPage) {
            FastItemDestroyCheckbox = (CButtonWnd*)GCIB(OptionsGeneralPage, "OGP_FastItemDestroyCheckbox");   // 0x005fdc14
            GuildInvitesCheckbox = (CButtonWnd*)GCIB(OptionsGeneralPage, "OGP_GuildInvitesCheckbox");   // 0x005fdbf8
            LootAutosplitCheckbox = (CButtonWnd*)GCIB(OptionsGeneralPage, "OGP_LootAutosplitCheckbox");   // 0x005fdbdc
            AnonymousCheckbox = (CButtonWnd*)GCIB(OptionsGeneralPage, "OGP_AnonymousCheckbox");   // 0x005fdbc4
            RoleplayingCheckbox = (CButtonWnd*)GCIB(OptionsGeneralPage, "OGP_RoleplayingCheckbox");   // 0x005fdbac
            LoadSkinButton = (CButtonWnd*)GCIB(OptionsGeneralPage, "OGP_LoadSkinButton");   // 0x005fdb98
            PlayerTradeCombobox = (CComboWnd*)GCIB(OptionsGeneralPage, "OGP_PlayerTradeCombobox");   // 0x005fdb80
            ItemDroppingCombobox = (CComboWnd*)GCIB(OptionsGeneralPage, "OGP_ItemDroppingCombobox");   // 0x005fdb64
            SoundRealismSlider = (CSliderWnd*)GCIB(OptionsGeneralPage, "OGP_SoundRealismSlider");   // 0x005fdb4c
            SoundRealismValueLabel = (CLabel*)GCIB(OptionsGeneralPage, "OGP_SoundRealismValueLabel");   // 0x005fdb30
            MusicVolumeSlider = (CSliderWnd*)GCIB(OptionsGeneralPage, "OGP_MusicVolumeSlider");   // 0x005fdb18
            MusicVolumeValueLabel = (CLabel*)GCIB(OptionsGeneralPage, "OGP_MusicVolumeValueLabel");   // 0x005fdafc
            SoundVolumeSlider = (CSliderWnd*)GCIB(OptionsGeneralPage, "OGP_SoundVolumeSlider");   // 0x005fdae4
            SoundVolumeValueLabel = (CLabel*)GCIB(OptionsGeneralPage, "OGP_SoundVolumeValueLabel");   // 0x005fdac8
        } else {
            FastItemDestroyCheckbox = 0; GuildInvitesCheckbox = 0; LootAutosplitCheckbox = 0; AnonymousCheckbox = 0;
            RoleplayingCheckbox = 0; LoadSkinButton = 0; PlayerTradeCombobox = 0; ItemDroppingCombobox = 0;
            SoundRealismSlider = 0; SoundRealismValueLabel = 0; MusicVolumeSlider = 0; MusicVolumeValueLabel = 0;
            SoundVolumeSlider = 0; SoundVolumeValueLabel = 0;
        }
        if (PlayerTradeCombobox) COL(PlayerTradeCombobox);
        if (ItemDroppingCombobox) COL(ItemDroppingCombobox);
        if (SoundRealismSlider) TICK(SoundRealismSlider, 0x15);
        if (MusicVolumeSlider) TICK(MusicVolumeSlider, 0x15);
        if (SoundVolumeSlider) TICK(SoundVolumeSlider, 0x15);

        OptionsDisplayPage = (CPageWnd*)GCIB(this, "OptionsDisplayPage");   // 0x005fdab4
        if (OptionsDisplayPage) {
            PCNamesCheckbox = (CButtonWnd*)GCIB(OptionsDisplayPage, "ODP_PCNamesCheckbox");   // 0x005fdaa0
            NPCNamesCheckbox = (CButtonWnd*)GCIB(OptionsDisplayPage, "ODP_NPCNamesCheckbox");   // 0x005fda88
            LevelOfDetailCheckbox = (CButtonWnd*)GCIB(OptionsDisplayPage, "ODP_LevelOfDetailCheckbox");   // 0x005fda6c
            GammaSlider = (CSliderWnd*)GCIB(OptionsDisplayPage, "ODP_GammaSlider");   // 0x005fda5c
            GammaValueLabel = (CLabel*)GCIB(OptionsDisplayPage, "ODP_GammaValueLabel");   // 0x005fda48
            ClipPlaneSlider = (CSliderWnd*)GCIB(OptionsDisplayPage, "ODP_ClipPlaneSlider");   // 0x005fda34
            ClipPlaneValueLabel = (CLabel*)GCIB(OptionsDisplayPage, "ODP_ClipPlaneValueLabel");   // 0x005fda1c
            VideoModesButton = (CButtonWnd*)GCIB(OptionsDisplayPage, "ODP_VideoModesButton");   // 0x005fda04
            ParticleDensityCombobox = (CComboWnd*)GCIB(OptionsDisplayPage, "ODP_ParticleDensityCombobox");   // 0x005fd9e8
            SkyCombobox = (CComboWnd*)GCIB(OptionsDisplayPage, "ODP_SkyCombobox");   // 0x005fd9d8
            FadeDelaySlider = (CSliderWnd*)GCIB(OptionsDisplayPage, "ODP_FadeDelaySlider");   // 0x005fd9c4
            FadeDelayValueLabel = (CLabel*)GCIB(OptionsDisplayPage, "ODP_FadeDelayValueLabel");   // 0x005fd9ac
            FadeDurationSlider = (CSliderWnd*)GCIB(OptionsDisplayPage, "ODP_FadeDurationSlider");   // 0x005fd994
            FadeDurationValueLabel = (CLabel*)GCIB(OptionsDisplayPage, "ODP_FadeDurationValueLabel");   // 0x005fd978
            WindowAlphaSlider = (CSliderWnd*)GCIB(OptionsDisplayPage, "ODP_WindowAlphaSlider");   // 0x005fd960
            WindowAlphaValueLabel = (CLabel*)GCIB(OptionsDisplayPage, "ODP_WindowAlphaValueLabel");   // 0x005fd944
            FadeToAlphaSlider = (CSliderWnd*)GCIB(OptionsDisplayPage, "ODP_FadeToAlphaSlider");   // 0x005fd92c
            FadeToAlphaValueLabel = (CLabel*)GCIB(OptionsDisplayPage, "ODP_FadeToAlphaValueLabel");   // 0x005fd910
            SpellParticlesDensityCombobox = (CComboWnd*)GCIB(OptionsDisplayPage, "ODP_SpellParticlesDensityCombobox");   // 0x005fd8ec
            SpellParticlesNearClipCombobox = (CComboWnd*)GCIB(OptionsDisplayPage, "ODP_SpellParticlesNearClipCombobox");   // 0x005fd8c8
            SpellParticlesOpacitySlider = (CSliderWnd*)GCIB(OptionsDisplayPage, "ODP_SpellParticlesOpacitySlider");   // 0x005fd8a8
            SpellParticlesOpacityValueLabel = (CLabel*)GCIB(OptionsDisplayPage, "ODP_SpellParticlesOpacityValueLabel");   // 0x005fd884
        } else {
            PCNamesCheckbox = 0; NPCNamesCheckbox = 0; LevelOfDetailCheckbox = 0; GammaSlider = 0;
            GammaValueLabel = 0; ClipPlaneSlider = 0; ClipPlaneValueLabel = 0; VideoModesButton = 0;
            ParticleDensityCombobox = 0; SkyCombobox = 0; FadeDelaySlider = 0; FadeDelayValueLabel = 0;
            FadeDurationSlider = 0; FadeDurationValueLabel = 0; WindowAlphaSlider = 0; WindowAlphaValueLabel = 0;
            FadeToAlphaSlider = 0; FadeToAlphaValueLabel = 0; SpellParticlesDensityCombobox = 0; SpellParticlesNearClipCombobox = 0;
            SpellParticlesOpacitySlider = 0; SpellParticlesOpacityValueLabel = 0;
        }
        if (SkyCombobox) COL(SkyCombobox);
        if (SpellParticlesDensityCombobox) COL(SpellParticlesDensityCombobox);
        if (SpellParticlesNearClipCombobox) COL(SpellParticlesNearClipCombobox);
        if (ParticleDensityCombobox) COL(ParticleDensityCombobox);
        if (GammaSlider) TICK(GammaSlider, 8);
        if (ClipPlaneSlider) TICK(ClipPlaneSlider, 0x15);
        if (FadeDelaySlider) TICK(FadeDelaySlider, 0x15);
        if (FadeDurationSlider) TICK(FadeDurationSlider, 0x14);
        if (WindowAlphaSlider) TICK(WindowAlphaSlider, 0xe6);
        if (FadeToAlphaSlider) TICK(FadeToAlphaSlider, 0x100);
        if (SpellParticlesOpacitySlider) TICK(SpellParticlesOpacitySlider, 0x65);

        GlobalFadeDelay = g_pCXWndManager->GetGlobalFadeDelay();   // 0x00809db4; 0x005a11b0
        GlobalFadeDuration = g_pCXWndManager->GetGlobalFadeDuration();   // 0x00809db4; 0x005a10f0
        GlobalAlpha = g_pCXWndManager->GetGlobalAlpha();   // 0x00809db4; 0x005a1270
        GlobalFadeToAlpha = g_pCXWndManager->GetGlobalFadeToAlpha();   // 0x00809db4; 0x005a1370
        FrameCount = 0;

        OptionsMousePage = (CPageWnd*)GCIB(this, "OptionsMousePage");   // 0x005fd870
        if (OptionsMousePage) {
            InvertYAxisCheckbox = (CButtonWnd*)GCIB(OptionsMousePage, "OMP_InvertYAxisCheckbox");   // 0x005fd858
            LookSpringCheckbox = (CButtonWnd*)GCIB(OptionsMousePage, "OMP_LookSpringCheckbox");   // 0x005fd840
            MouseLookCheckbox = (CButtonWnd*)GCIB(OptionsMousePage, "OMP_MouseLookCheckbox");   // 0x005fd828
            MouseSensitivitySlider = (CSliderWnd*)GCIB(OptionsMousePage, "OMP_MouseSensitivitySlider");   // 0x005fd80c
            MouseSensitivityValueLabel = (CLabel*)GCIB(OptionsMousePage, "OMP_MouseSensitivityValueLabel");   // 0x005fd7ec
        } else {
            InvertYAxisCheckbox = 0; LookSpringCheckbox = 0; MouseLookCheckbox = 0;
            MouseSensitivitySlider = 0; MouseSensitivityValueLabel = 0;
        }
        if (MouseSensitivitySlider) TICK(MouseSensitivitySlider, 8);

        OptionsKeyboardPage = (CPageWnd*)GCIB(this, "OptionsKeyboardPage");   // 0x005fd7d8
        if (OptionsKeyboardPage) {
            KeyboardFilterCombobox = (CComboWnd*)GCIB(OptionsKeyboardPage, "OKP_KeyboardFilterCombobox");   // 0x005fd7bc
            KeyboardAssignmentList = (CListWnd*)GCIB(OptionsKeyboardPage, "OKP_KeyboardAssignmentList");   // 0x005fd7a0
            DefaultKeysButton = (CButtonWnd*)GCIB(OptionsKeyboardPage, "OKP_DefaultKeysButton");   // 0x005fd788
        } else {
            KeyboardFilterCombobox = 0; KeyboardAssignmentList = 0; DefaultKeysButton = 0;
        }
        if (KeyboardFilterCombobox) COL(KeyboardFilterCombobox);
        if (KeyboardAssignmentList) KeyboardAssignmentList->WindowStyleFlags &= ~0x10000;
        if (KeyboardAssignmentList) KeyboardAssignmentList->HeaderTextColor = 0xff8aa3ff;

        {
            for (int k = 0; k < 0x100; k++) KeyMaps[k].category = 0;
        }
        KeyAssignmentRow |= -1;
        KeyAssignmentColumn |= -1;

        OptionsChatPage = (CPageWnd*)GCIB(this, "OptionsChatPage");   // 0x005fd778
        if (OptionsChatPage) {
            int i = 0;
            for (; i < 10; i++) {
                char buf[128];
                sprintf(buf, "Chat%d", i);  // 0x005c5f6c; 0x005fd770
                Chat[i] = (CButtonWnd*)GCIB(OptionsChatPage, buf);
            }
            DamageShields = (CButtonWnd*)GCIB(OptionsChatPage, "DamageShields");   // 0x005fd760
            NPCSpells = (CButtonWnd*)GCIB(OptionsChatPage, "NPCSpells");   // 0x005fd754
            PCSpellsComboBox = (CXWnd*)GCIB(OptionsChatPage, "PCSpellsComboBox");   // 0x005fd740
            BardSongsComboBox = (CXWnd*)GCIB(OptionsChatPage, "BardSongsComboBox");   // 0x005fd72c
            CriticalSpellsComboBox = (CXWnd*)GCIB(OptionsChatPage, "CriticalSpellsComboBox");   // 0x005fd714
            CriticalMeleeComboBox = (CXWnd*)GCIB(OptionsChatPage, "CriticalMeleeComboBox");   // 0x005fd6fc
        } else {
            for (int i = 0; i < 10; i++) Chat[i] = 0;
            DamageShields = 0; NPCSpells = 0; PCSpellsComboBox = 0;
            BardSongsComboBox = 0; CriticalSpellsComboBox = 0; CriticalMeleeComboBox = 0;
        }
        if (PCSpellsComboBox) COL(PCSpellsComboBox);
        if (BardSongsComboBox) COL(BardSongsComboBox);
        if (CriticalSpellsComboBox) COL(CriticalSpellsComboBox);
        if (CriticalMeleeComboBox) COL(CriticalMeleeComboBox);

        OptionsColorPage = (CPageWnd*)GCIB(this, "OptionsColorPage");   // 0x005fd6e8
        if (OptionsColorPage) {
            int i = 0;
            for (; i < 0x48; i++) {
                char buf[128];
                sprintf(buf, "UserColor%d", i);  // 0x005c5f6c; 0x005fd6dc
                UserColor[i] = (CXWnd*)GCIB(OptionsColorPage, buf);
            }
            UserColorDefault = (CXWnd*)GCIB(OptionsColorPage, "UserColorDefault");   // 0x005fd6c8
        } else {
            for (int i = 0; i < 0x48; i++) UserColor[i] = 0;
            UserColorDefault = 0;
        }

        SyncGeneralPage();   // 0x0042a4b2
        SyncDisplayPage();
        SyncMousePage();   // 0x0042a82e
        InitKeyboardPage();   // 0x0042a9b5
        SyncChatPage();   // 0x0042a897
        SyncColorPage();   // 0x0042a953
        COptionsWnd::Deactivate();   // 0x0042b274 (qualified: a direct call)
        Timestamp = g_pDisplay->GameTimeMs;
    }
}
