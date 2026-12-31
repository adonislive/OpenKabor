// CActionsWnd.h -- shared class header.
// Base CSidlScreenWnd (the ctor 0x004025c2 calls the CSidlScreenWnd ctor); `new 0x1ec`; vtable 0x005e3534.
// Members: the folder's member-form definers (names from the labels, types from the definers; local string / rect
// stand-ins as CXStr / CXRect, other local pointers as void*). Not declared yet: ctors / dtors (the later ctor /
// dtor step), overrides of base virtuals, members whose definers did not stay byte-identical on these types.
#ifndef CACTIONSWND_H
#define CACTIONSWND_H

#include "CSidlScreenWnd.h"
#include "CXStr.h"
#include "CXRect.h"

class CButtonWnd;
class CLabel;
class CPageWnd;
class CTabWnd;
class CXWnd;
class CActionsWnd : public CSidlScreenWnd {   // vtable 0x005e3534
public:
    CButtonWnd* GetAbilityBtn(int i);                                         // 0x00402fda (Mac, PPC and MMOBUGS's name; ours: getButtonAtIndex. Returns the abilities page's button i)
    int RedirectActivateTo(CPageWnd* page);                                         // 0x004030d0 (MMOBUGS's name; ours: SetSkillTypesForPage. The page being entered: the abilities page -> AbilitiesPageActivate 0x00403580, the combat page -> CombatPageActivate 0x00403749, the main and socials pages nothing)
    int AbilitiesPageActivate();                                              // 0x00403580 (MMOBUGS's name; ours: SetSkillTypesForAbilitiesPage. CSkillsSelectWnd::SetTypesToDisplay(3) 0x004325c0: every usable skill, timed or not)
    int CombatPageActivate();                                                 // 0x00403749 (MMOBUGS's name; ours: SetSkillTypesForCombatPage. CSkillsSelectWnd::SetTypesToDisplay(2) 0x004325c0: only the timed skills)
    CActionsWnd(int*);
    int AbilitiesPageOnProcessFrame();                                        // 0x004035ac (Mac, PPC and MMOBUGS's name; ours: UpdateAbilityButtonStates)
    int  AbilitiesPageDeactivate();                                                      // 0x00403590 (MMOBUGS's name; ours: CloseSkillsSelectForAbilitiesPage. g_pSkillsSelectWnd->Deactivate() 0x00432422, SelectedAbility = -1)
    int  CombatPageDeactivate();                                                         // 0x00403759 (MMOBUGS's name; ours: CloseSkillsSelectForCombatPage. g_pSkillsSelectWnd->Deactivate() 0x00432422, SelectedSkill = -1)
    int MainPageActivate();                                                  // 0x00413b14 (MMOBUGS's name; the same return-0 body, a placed fold)
    int SocialsPageActivate();                                               // 0x00413b14 (MMOBUGS's name; does nothing: the binary's shared return-0 body, a placed fold)
    int MainPageDeactivate();                                                // 0x00413b14 (MMOBUGS's name; the same return-0 body: RedirectDeactivateTo 0x00403118's call resolves to _ReturnZero, dedefine.txt rename)
    int SocialsPageDeactivate();                                             // 0x00413b14 (MMOBUGS's name; the same return-0 body, a placed fold)
    void UpdateButtonText();                                                  // 0x00402b44
    int GetCurrentPageEnum() const;                                           // 0x00402d20 (Mac, PPC and MMOBUGS's name; ours: GetCurrentTabIndex. Returns 0-3: main, abilities, combat, socials)
    void KeyMapUpdated();                                                     // 0x00402e45 (Mac, PPC and MMOBUGS's name; ours: KeyMapUpdated_UpdateActionWindowKeyTooltips)
    void SelectSkillForAbilityBtn(int);                                       // 0x00402f8c
    void SelectSkillForCombatBtn(int);                                        // 0x00402fe8
    CButtonWnd* GetCombatBtn(int i);                                          // 0x00403036 (returns CombatButton[i]: [0] melee, [1] range, [2..5] the four ability buttons)
    CButtonWnd* GetMenuBtn(int i);                                            // 0x00403044 (Mac, PPC and MMOBUGS's name; ours: GetActionButton. Returns the main page's button i)
    int RedirectDeactivateTo(CPageWnd* page);                                       // 0x00403118 (MMOBUGS's name; ours: CloseSkillsSelectForPage. The page being left: the abilities page -> AbilitiesPageDeactivate 0x00403590, the combat page -> CombatPageDeactivate 0x00403759, the main and socials pages nothing)
    int RedirectOnProcessFrameTo(CPageWnd* page);                             // 0x00403160 (MMOBUGS's name; ours: PageOnProcessFrame. Calls the page's per-frame function)
    int RedirectWndNotificationTo(CPageWnd* page, CXWnd* sender, unsigned int notificationType, void* notificationData);   // 0x004031a8 (MMOBUGS's name; ours: HandleTabPageNotification. Passes a notification to the page's handler)
    int MainPageOnProcessFrame();                                             // 0x00403213
    int MainPageWndNotification(CXWnd* sender, unsigned int notificationType, void* notificationData);        // 0x004033a0
    int AbilitiesPageWndNotification(CXWnd* sender, unsigned int notificationType, void* notificationData);   // 0x0040362b
    int CombatPageOnProcessFrame();                                           // 0x00403775 (Mac, PPC and MMOBUGS's name; our earlier UpdateAbilitiesPageButtonStates named the wrong page)
    int CombatPageWndNotification(CXWnd* sender, unsigned int notificationType, void* notificationData);      // 0x00403829
    int SocialsPageOnProcessFrame();                                          // 0x004039f4
    int SocialsPageWndNotification(CXWnd* sender, unsigned int notificationType, void* notificationData);     // 0x00403a68
    void Activate(int);                                                       // 0x00402ae1 (ordinary member; not a base virtual)
    virtual void Deactivate();                                                // 0x00402d61 (override of CXWnd::Deactivate)
    virtual int OnProcessFrame();                                             // 0x00402d86 (override of CXWnd::OnProcessFrame)
    virtual int WndNotification(CXWnd*, unsigned int, void*);                          // 0x00402dde (override of CSidlScreenWnd::WndNotification)

    CTabWnd*      ActionsSubwindows;        // +0x134  GetChildItem("ACTW_ActionsSubwindows"), xml TabBox
    CPageWnd*     ActionsMainPage;          // +0x138  GetChildItem("ActionsMainPage"), xml Page
    CButtonWnd*   WhoButton;                // +0x13C  GetChildItem("AMP_WhoButton"), xml Button
    CButtonWnd*   InviteButton;             // +0x140  GetChildItem("AMP_InviteButton"), xml Button
    CButtonWnd*   FollowButton;             // +0x144  GetChildItem("AMP_FollowButton"), xml Button
    CButtonWnd*   DisbandButton;            // +0x148  GetChildItem("AMP_DisbandButton"), xml Button
    CButtonWnd*   CampButton;               // +0x14C  GetChildItem("AMP_CampButton"), xml Button
    CButtonWnd*   SitButton;                // +0x150  GetChildItem("AMP_SitButton"), xml Button
    CButtonWnd*   StandButton;              // +0x154  GetChildItem("AMP_StandButton"), xml Button
    CButtonWnd*   RunButton;                // +0x158  GetChildItem("AMP_RunButton"), xml Button
    CButtonWnd*   WalkButton;               // +0x15C  GetChildItem("AMP_WalkButton"), xml Button
    CPageWnd*     ActionsAbilitiesPage;     // +0x160  GetChildItem("ActionsAbilitiesPage"), xml Page
    CButtonWnd*   AAP_AbilityButton[6];     // +0x164  GetChildItem("AAP_FirstAbilityButton") .. ("AAP_SixthAbilityButton"), xml Button; UpdateButtonText,
                                            //         AbilitiesPageOnProcessFrame 0x004035ac, AbilitiesPageWndNotification 0x0040362b and GetAbilityBtn 0x00402fda index them
    int           SelectedAbility;          // +0x17C  our local name selectedAbility; 3 reads, 4 writes: AbilitiesPageWndNotification, CActionsWnd
    CPageWnd*     ActionsCombatPage;        // +0x180  GetChildItem("ActionsCombatPage"), xml Page
    union {   // the combat page's six buttons: GetCombatBtn, SelectSkillForCombatBtn and CombatPageWndNotification index all six, the rest name them
        CButtonWnd* CombatButton[6];        // +0x184  [0] melee, [1] range, [2..5] the four ability buttons
        struct {
    CButtonWnd*   MeleeAttackButton;        // +0x184  GetChildItem("ACP_MeleeAttackButton"), xml Button
    CButtonWnd*   RangeAttackButton;        // +0x188  GetChildItem("ACP_RangeAttackButton"), xml Button
    CButtonWnd*   ACP_AbilityButton[4];     // +0x18C  GetChildItem("ACP_FirstAbilityButton") .. ("ACP_FourthAbilityButton"), xml Button; UpdateButtonText and
                                            //         CombatPageOnProcessFrame 0x00403775 index them
        };
    };
    int           SelectedSkill;            // +0x19C  our local name selectedSkill; 3 reads, 5 writes: CombatPageWndNotification, CActionsWnd
    CPageWnd*     ActionsSocialsPage;       // +0x1A0  GetChildItem("ActionsSocialsPage"), xml Page
    CButtonWnd*   SocialPageRightButton;    // +0x1A4  GetChildItem("ASP_SocialPageRightButton"), xml Button
    CButtonWnd*   SocialPageLeftButton;     // +0x1A8  GetChildItem("ASP_SocialPageLeftButton"), xml Button
    CLabel*       CurrentSocialPageLabel;   // +0x1AC  GetChildItem("ASP_CurrentSocialPageLabel"), xml Label
    CXWnd*        SocialButton[12];         // +0x1B0  GetChildItem("ASP_SocialButton%d")
    int           Unknown1E0;               // +0x1E0  0 reads, 1 writes: CActionsWnd
    int           LastProcessTime;          // +0x1E4  our local name lastProcessTime; 1 reads, 2 writes: OnProcessFrame 0x00402d86, CActionsWnd
    unsigned char Activated;              // +0x1E8  Activate sets it, Deactivate and the ctor clear it, OnProcessFrame runs while set; ExecuteCmd toggles the window on it, CSelectorWnd checks its button from it
    char          Unknown1E9[0x3];          // +0x1E9  no access found

};                                                                // 0x1EC bytes

#define g_pActionsWnd          g_0x0063d660   // 0x0063d660  new CActionsWnd

// The globals the aliases above name, declared once here for every includer (Replace local extern lists).
extern "C" CActionsWnd* g_0x0063d660;   // g_pActionsWnd

#endif // CACTIONSWND_H
