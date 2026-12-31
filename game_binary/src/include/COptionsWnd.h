// COptionsWnd.h -- shared class header.
// Base CSidlScreenWnd (the ctor 0x004297b5 calls the CSidlScreenWnd ctor 0x0056e1e0); `new 0xb8c` in
// CDisplay::InitGameUI 0x004a60b5; vtable 0x005e60f0; instance pointer = global 0x0063d634. Members: the
// folder's member-form definers, names from the labels; types from the definers (local string / rect / point stand-ins as
// CXStr / CXRect / CXPoint, other local pointers as void*). Not declared yet: ctor / dtor, overrides of base virtuals
// (Deactivate), helpers whose definers are not member-form.
#ifndef COPTIONSWND_H
#define COPTIONSWND_H

#include "CSidlScreenWnd.h"
#include "CXStr.h"

class CButtonWnd;
class CComboWnd;
class CLabel;
class CListWnd;
class CPageWnd;
class CSliderWnd;
class CTabWnd;
class CXWnd;

class CButtonWnd;
class COptionsWnd : public CSidlScreenWnd {   // vtable 0x005e60f0 (no user dtor: ~COptionsWnd 0x0042a46d and the scalar deleting dtor 0x0042a451 are compiler-generated)
public:
    struct KeyboardAssignmentData {   // PPC __ct__ / __dt__Q211COptionsWnd22KeyboardAssignmentDataFv (its ctor / dtor 0x00408ba8 / 0x00402247); Zeal KeyMapPair; 8 bytes
        CXStr name;                   // +0x00  Zeal
        int   category;               // +0x04  Zeal
    };
    COptionsWnd(CXWnd*);
    void SyncGeneralPage();                                                   // 0x0042a4b2
    void SyncDisplayPage();                                                   // 0x0042a5e5
    void SyncMousePage();                                                     // 0x0042a82e (MMOBUGS's name; ours was InitKeyboardAssignments, the name of 0x0042a9d7. Sets the mouse page's controls)
    void SyncChatPage();                                                      // 0x0042a897
    void SyncColorPage();                                                     // 0x0042a953 (MMOBUGS's name; ours: GetUserDefinedColor. Sets the color page's UserColor windows)
    void InitKeyboardPage();                                                  // 0x0042a9b5 (MMOBUGS's list's name; ours: UpdateKeyboardAssignmentList, Zeal's name for 0x0042b07b)
    void InitKeyboardAssignments();                                           // 0x0042a9d7 (Mac, PPC and MMOBUGS's name; ours: initkeyboardassignments. The default key bindings)
    void UpdateKeyboardAssignmentList();                                      // 0x0042b07b (Zeal's name at the address, game_ui.h:1123, and Mac's and PPC's; MMOBUGS's list: RefreshCurrentKeyboardAssignmentList; ours earlier: UpdateKeyboardCategoryList)
    void AddKeyboardAssignment(int, int, int);                                // 0x0042b21d (MMOBUGS's name; ours: InitKeyBind)
    void Activate();                                                          // 0x0042b25f
    void ResetKeysToDefault();                                                // 0x0042b399
    int RedirectOnProcessFrameTo(CPageWnd* page);                             // 0x0042b3e3 (Mac, PPC and MMOBUGS's name; ours: ProcessTabPageSelection. Calls the page's per-frame function)
    int RedirectWndNotificationTo(CPageWnd* page, CXWnd* sender, unsigned int notificationType, void* notificationData);   // 0x0042b449 (Mac, PPC and MMOBUGS's name and type)
    int RedirectHandleKeyboardMsgTo(CPageWnd* page, unsigned int keyCode, unsigned int keyState, int arg4);   // 0x0042b4e8 (MMOBUGS's name; ours: HandleTabPageKeyboardMessage. Passes a key to the page's handler)
    int GeneralPageWndNotification(CXWnd* sender, unsigned int notificationType, void* notificationData);   // 0x0042b532 (Mac, PPC and MMOBUGS's type)
    int GeneralPageOnProcessFrame();                                          // 0x0042b52a (MMOBUGS's name; ours: ProcessGeneralOptionsTab. Calls SyncGeneralPage 0x0042a4b2)
    int DisplayPageOnProcessFrame();                                          // 0x0042babf
    int MousePageOnProcessFrame();                                            // 0x0042c2ce (MMOBUGS's name; ours: InitializeKeyboardTab. Calls SyncMousePage 0x0042a82e)
    int ChatPageOnProcessFrame();                                             // 0x0042c737 (MMOBUGS's name; ours: ProcessChatOptionsTab. Calls SyncChatPage 0x0042a897)
    int ColorPageOnProcessFrame();                                            // 0x0042c73f (MMOBUGS's name; ours: ProcessUserDefinedColorTab. Calls SyncColorPage 0x0042a953)
    int KeyboardPageOnProcessFrame();                                         // 0x00413b14 (MMOBUGS's name; does nothing: the binary's shared return-0 body, reached through dedefine.txt's rename line)
    int DisplayPageWndNotification(CXWnd* sender, unsigned int notificationType, void* notificationData);   // 0x0042bba3 (Mac, PPC and MMOBUGS's type)
    int MousePageWndNotification(CXWnd* sender, unsigned int notificationType, void* notificationData);   // 0x0042c2d6 (Mac, PPC and MMOBUGS's type)
    int KeyboardPageWndNotification(CXWnd* sender, unsigned int notificationType, void* notificationData);   // 0x0042c41c (Mac, PPC and MMOBUGS's type)
    int KeyboardPageHandleKeyboardMsg(unsigned int, unsigned int, int);                // 0x0042c4fb
    int ChatPageWndNotification(CXWnd* sender, unsigned int notificationType, void* notificationData);   // 0x0042c747 (Mac, PPC and MMOBUGS's type)
    int ColorPageWndNotification(CXWnd* sender, unsigned int notificationType, void* notificationData);   // 0x0042c85b (Mac, PPC and MMOBUGS's type)
    void SaveColors(int, int, int, int);                                      // 0x0042c92b
    void RestoreDefaultColors();                                              // 0x0042ca2a
    void SetBagOptions(int, int);                                             // 0x0042ca66
    int RedirectDeactivateTo(CPageWnd* page);                                 // 0x0042b50f (MMOBUGS's name; ours: KeyboardPageCancelKeypressAssignment(int). For the page being left it calls that page's deactivate)
    int KeyboardPageDeactivate();                                             // 0x0042c69b (MMOBUGS's name; ours: CancelKeyboardAssignment. Cancels a key assignment in progress)
    void KeyboardPageCancelKeypressAssignment();                              // 0x0042c6a3
    virtual int HandleKeyboardMsg(unsigned int, unsigned int, bool);          // 0x0042b36d (override of CXWnd::HandleKeyboardMsg; vtable slot 26)
    virtual void Deactivate();                                                // 0x0042b274 (override of CXWnd::Deactivate)
    virtual int OnProcessFrame();                                             // 0x0042b2a2 (override of CXWnd::OnProcessFrame; vtable slot 43)
    virtual int WndNotification(CXWnd*, unsigned int, void*);                          // 0x0042b2f8 (override of CSidlScreenWnd::WndNotification)

    CTabWnd*      OptionsSubwindows;                // +0x134  GetChildItem("OPTW_OptionsSubwindows"), xml TabBox
    CPageWnd*     OptionsGeneralPage;               // +0x138  GetChildItem("OptionsGeneralPage"), xml Page
    CButtonWnd*   FastItemDestroyCheckbox;          // +0x13C  GetChildItem("OGP_FastItemDestroyCheckbox"), xml Button
    CButtonWnd*   GuildInvitesCheckbox;             // +0x140  GetChildItem("OGP_GuildInvitesCheckbox"), xml Button
    CButtonWnd*   LootAutosplitCheckbox;            // +0x144  GetChildItem("OGP_LootAutosplitCheckbox"), xml Button
    CButtonWnd*   AnonymousCheckbox;                // +0x148  GetChildItem("OGP_AnonymousCheckbox"), xml Button
    CButtonWnd*   RoleplayingCheckbox;              // +0x14C  GetChildItem("OGP_RoleplayingCheckbox"), xml Button
    CComboWnd*    PlayerTradeCombobox;              // +0x150  GetChildItem("OGP_PlayerTradeCombobox"), xml Combobox
    CComboWnd*    ItemDroppingCombobox;             // +0x154  GetChildItem("OGP_ItemDroppingCombobox"), xml Combobox
    CSliderWnd*   SoundRealismSlider;               // +0x158  GetChildItem("OGP_SoundRealismSlider"), xml Slider
    CLabel*       SoundRealismValueLabel;           // +0x15C  GetChildItem("OGP_SoundRealismValueLabel"), xml Label
    CSliderWnd*   MusicVolumeSlider;                // +0x160  GetChildItem("OGP_MusicVolumeSlider"), xml Slider
    CLabel*       MusicVolumeValueLabel;            // +0x164  GetChildItem("OGP_MusicVolumeValueLabel"), xml Label
    CSliderWnd*   SoundVolumeSlider;                // +0x168  GetChildItem("OGP_SoundVolumeSlider"), xml Slider
    CLabel*       SoundVolumeValueLabel;            // +0x16C  GetChildItem("OGP_SoundVolumeValueLabel"), xml Label
    CButtonWnd*   LoadSkinButton;                   // +0x170  GetChildItem("OGP_LoadSkinButton"), xml Button
    CPageWnd*     OptionsDisplayPage;               // +0x174  GetChildItem("OptionsDisplayPage"), xml Page
    CButtonWnd*   PCNamesCheckbox;                  // +0x178  GetChildItem("ODP_PCNamesCheckbox"), xml Button
    CButtonWnd*   NPCNamesCheckbox;                 // +0x17C  GetChildItem("ODP_NPCNamesCheckbox"), xml Button
    CButtonWnd*   LevelOfDetailCheckbox;            // +0x180  GetChildItem("ODP_LevelOfDetailCheckbox"), xml Button
    CSliderWnd*   GammaSlider;                      // +0x184  GetChildItem("ODP_GammaSlider"), xml Slider
    CLabel*       GammaValueLabel;                  // +0x188  GetChildItem("ODP_GammaValueLabel"), xml Label
    CSliderWnd*   ClipPlaneSlider;                  // +0x18C  GetChildItem("ODP_ClipPlaneSlider"), xml Slider
    CLabel*       ClipPlaneValueLabel;              // +0x190  GetChildItem("ODP_ClipPlaneValueLabel"), xml Label
    CButtonWnd*   VideoModesButton;                 // +0x194  GetChildItem("ODP_VideoModesButton"), xml Button
    CComboWnd*    ParticleDensityCombobox;          // +0x198  GetChildItem("ODP_ParticleDensityCombobox"), xml Combobox
    CComboWnd*    SkyCombobox;                      // +0x19C  GetChildItem("ODP_SkyCombobox"), xml Combobox
    CSliderWnd*   FadeDelaySlider;                  // +0x1A0  GetChildItem("ODP_FadeDelaySlider"), xml Slider
    CLabel*       FadeDelayValueLabel;              // +0x1A4  GetChildItem("ODP_FadeDelayValueLabel"), xml Label
    CSliderWnd*   FadeDurationSlider;               // +0x1A8  GetChildItem("ODP_FadeDurationSlider"), xml Slider
    CLabel*       FadeDurationValueLabel;           // +0x1AC  GetChildItem("ODP_FadeDurationValueLabel"), xml Label
    CSliderWnd*   WindowAlphaSlider;                // +0x1B0  GetChildItem("ODP_WindowAlphaSlider"), xml Slider
    CLabel*       WindowAlphaValueLabel;            // +0x1B4  GetChildItem("ODP_WindowAlphaValueLabel"), xml Label
    CSliderWnd*   FadeToAlphaSlider;                // +0x1B8  GetChildItem("ODP_FadeToAlphaSlider"), xml Slider
    CLabel*       FadeToAlphaValueLabel;            // +0x1BC  GetChildItem("ODP_FadeToAlphaValueLabel"), xml Label
    CComboWnd*    SpellParticlesDensityCombobox;    // +0x1C0  GetChildItem("ODP_SpellParticlesDensityCombobox"), xml Combobox
    CComboWnd*    SpellParticlesNearClipCombobox;   // +0x1C4  GetChildItem("ODP_SpellParticlesNearClipCombobox"), xml Combobox
    CSliderWnd*   SpellParticlesOpacitySlider;      // +0x1C8  GetChildItem("ODP_SpellParticlesOpacitySlider"), xml Slider
    CLabel*       SpellParticlesOpacityValueLabel;  // +0x1CC  GetChildItem("ODP_SpellParticlesOpacityValueLabel"), xml Label
    int           GlobalAlpha;                      // +0x1D0  Zeal
    int           GlobalFadeToAlpha;                // +0x1D4  Zeal
    int           GlobalFadeDelay;                  // +0x1D8  Zeal
    int           GlobalFadeDuration;               // +0x1DC  Zeal
    int           FrameCount;                       // +0x1E0  our local name frameCount; 1 reads, 3 writes: DisplayPageOnProcessFrame, COptionsWnd
    CPageWnd*     OptionsMousePage;                 // +0x1E4  GetChildItem("OptionsMousePage"), xml Page
    CButtonWnd*   InvertYAxisCheckbox;              // +0x1E8  GetChildItem("OMP_InvertYAxisCheckbox"), xml Button
    CButtonWnd*   LookSpringCheckbox;               // +0x1EC  GetChildItem("OMP_LookSpringCheckbox"), xml Button
    CButtonWnd*   MouseLookCheckbox;                // +0x1F0  GetChildItem("OMP_MouseLookCheckbox"), xml Button
    CSliderWnd*   MouseSensitivitySlider;           // +0x1F4  GetChildItem("OMP_MouseSensitivitySlider"), xml Slider
    CLabel*       MouseSensitivityValueLabel;       // +0x1F8  GetChildItem("OMP_MouseSensitivityValueLabel"), xml Label
    CPageWnd*     OptionsKeyboardPage;              // +0x1FC  GetChildItem("OptionsKeyboardPage"), xml Page
    CComboWnd*    KeyboardFilterCombobox;           // +0x200  GetChildItem("OKP_KeyboardFilterCombobox"), xml Combobox
    CListWnd*     KeyboardAssignmentList;           // +0x204  GetChildItem("OKP_KeyboardAssignmentList"), xml Listbox
    CButtonWnd*   DefaultKeysButton;                // +0x208  GetChildItem("OKP_DefaultKeysButton"), xml Button
    KeyboardAssignmentData KeyMaps[256];            // +0x20C  Zeal KeyMapPair: CXStr name, int category; 8 bytes each; ends exactly at KeyAssignmentRow
    int           KeyAssignmentRow;                 // +0xA0C  Zeal: Set to -1 in constructor. List row.
    int           KeyAssignmentColumn;              // +0xA10  Zeal: Set to -1 in constructor. List col: 1 = primary, 2 = alt key
    CPageWnd*     OptionsChatPage;                  // +0xA14  GetChildItem("OptionsChatPage"), xml Page
    CButtonWnd*   Chat[10];                         // +0xA18  GetChildItem("Chat%d"): check boxes; SyncChatPage sets them, ChatPageWndNotification reads Checked
    CButtonWnd*   DamageShields;                    // +0xA40  GetChildItem("DamageShields"), a check box (ChatPageWndNotification reads Checked)
    CButtonWnd*   NPCSpells;                        // +0xA44  GetChildItem("NPCSpells"), a check box (ChatPageWndNotification reads Checked)
    CXWnd*        PCSpellsComboBox;                 // +0xA48  GetChildItem("PCSpellsComboBox")
    CXWnd*        BardSongsComboBox;                // +0xA4C  GetChildItem("BardSongsComboBox")
    CXWnd*        CriticalSpellsComboBox;           // +0xA50  GetChildItem("CriticalSpellsComboBox")
    CXWnd*        CriticalMeleeComboBox;            // +0xA54  GetChildItem("CriticalMeleeComboBox")
    CPageWnd*     OptionsColorPage;                 // +0xA58  GetChildItem("OptionsColorPage"), xml Page
    CXWnd*        ColorPageWidget;                  // +0xA5C  our local name colorPageWidget: the UserColor window the color picker was opened for (ColorPageWndNotification); WndNotification passes the picker's result to its parent
    CXWnd*        UserColorDefault;                 // +0xA60  GetChildItem("UserColorDefault")
    CXWnd*        UserColor[72];                    // +0xA64  GetChildItem("UserColor%d")
    unsigned char Activated;                          // +0xB84  Activate sets it, Deactivate and the ctor clear it, OnProcessFrame runs while set; ExecuteCmd toggles the window on it, CSelectorWnd checks its button from it
    char          UnknownB85[0x3];                  // +0xB85  no access found
    int           Timestamp;                        // +0xB88  Zeal: Set to diplay tick time in constructor.

};                                                                  // 0xB8C bytes

#define g_pOptionsWnd          g_0x0063d634   // 0x0063d634  new COptionsWnd

// The globals the aliases above name, declared once here for every includer (Replace local extern lists).
extern "C" COptionsWnd* g_0x0063d634;   // g_pOptionsWnd

#endif // COPTIONSWND_H
