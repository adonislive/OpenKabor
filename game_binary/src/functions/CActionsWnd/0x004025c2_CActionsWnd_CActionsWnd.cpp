#include "CDisplay.h"
#include "CActionsWnd.h"
#include <stdio.h>  // sprintf (the real C runtime header)
#include "CInvSlotMgr.h"
// 0x004025c2 CActionsWnd::CActionsWnd
// Pattern: CCastSpellWnd/CInventoryWnd ctor: SEH __EH_prolog + base ctor via temp CXStr,
// if(XMLData) guard, CreateChildren, named GetChildItem run, Show calls, FindInvSlot blocks,
// sprintf loop for numbered children, final inits.



#include "CXStr.h"

#include "CXWnd.h"



#include "CSidlScreenWnd.h"
#include "CButtonWnd.h"
#include "CInvSlot.h"
#include "CSkillsSelectWnd.h"
#include "CControlTemplate.h"


// 0x004025c2
CActionsWnd::CActionsWnd(int* parent)
    : CSidlScreenWnd((CXWnd*)parent, CXStr("ActionsWindow"), -1, 0), ActionsSubwindows(0)   // field_134 in the init list: eqgame stores it before the vptr; 0x005fb630
{
    // (the compiler's vptr store, ??_7CActionsWnd 0x005e3534; was the raw number *(int*)this = 0x5e3534 here)
    if (SidlPiece) {
        WindowStyleFlags |= ((CControlTemplate*)SidlPiece)->Style | 0x800;
        CreateChildren();
        ActionsSubwindows = (CTabWnd*)GetChildItem(CXStr("ACTW_ActionsSubwindows"));   // 0x005fb618
        ActionsMainPage = (CPageWnd*)GetChildItem(CXStr("ActionsMainPage"));   // 0x005fb608
        WhoButton = (CButtonWnd*)GetChildItem(CXStr("AMP_WhoButton"));   // 0x005fb5f8
        InviteButton = (CButtonWnd*)GetChildItem(CXStr("AMP_InviteButton"));   // 0x005fb5e4
        FollowButton = (CButtonWnd*)GetChildItem(CXStr("AMP_FollowButton"));   // 0x005fb5d0
        DisbandButton = (CButtonWnd*)GetChildItem(CXStr("AMP_DisbandButton"));   // 0x005fb5bc
        CampButton = (CButtonWnd*)GetChildItem(CXStr("AMP_CampButton"));   // 0x005fb5ac
        SitButton = (CButtonWnd*)GetChildItem(CXStr("AMP_SitButton"));   // 0x005fb59c
        StandButton = (CButtonWnd*)GetChildItem(CXStr("AMP_StandButton"));   // 0x005fb58c
        RunButton = (CButtonWnd*)GetChildItem(CXStr("AMP_RunButton"));   // 0x005fb57c
        WalkButton = (CButtonWnd*)GetChildItem(CXStr("AMP_WalkButton"));   // 0x005fb56c
        ((CXWnd*)(int)InviteButton)->Show(1, 1);
        ((CXWnd*)(int)FollowButton)->Show(0, 1);
        ((CXWnd*)(int)SitButton)->Show(1, 1);
        ((CXWnd*)(int)StandButton)->Show(0, 1);
        ((CXWnd*)(int)RunButton)->Show(1, 1);
        ((CXWnd*)(int)WalkButton)->Show(0, 1);
        ActionsAbilitiesPage = (CPageWnd*)GetChildItem(CXStr("ActionsAbilitiesPage"));   // 0x005fb554
        AAP_AbilityButton[0] = (CButtonWnd*)GetChildItem(CXStr("AAP_FirstAbilityButton"));   // 0x005fb53c
        AAP_AbilityButton[1] = (CButtonWnd*)GetChildItem(CXStr("AAP_SecondAbilityButton"));   // 0x005fb524
        AAP_AbilityButton[2] = (CButtonWnd*)GetChildItem(CXStr("AAP_ThirdAbilityButton"));   // 0x005fb50c
        AAP_AbilityButton[3] = (CButtonWnd*)GetChildItem(CXStr("AAP_FourthAbilityButton"));   // 0x005fb4f4
        AAP_AbilityButton[4] = (CButtonWnd*)GetChildItem(CXStr("AAP_FifthAbilityButton"));   // 0x005fb4dc
        AAP_AbilityButton[5] = (CButtonWnd*)GetChildItem(CXStr("AAP_SixthAbilityButton"));   // 0x005fb4c4
        SelectedAbility = -1;
        ActionsCombatPage = (CPageWnd*)GetChildItem(CXStr("ActionsCombatPage"));   // 0x005fb4b0
        MeleeAttackButton = (CButtonWnd*)GetChildItem(CXStr("ACP_MeleeAttackButton"));   // 0x005fb498
        RangeAttackButton = (CButtonWnd*)GetChildItem(CXStr("ACP_RangeAttackButton"));   // 0x005fb480
        ACP_AbilityButton[0] = (CButtonWnd*)GetChildItem(CXStr("ACP_FirstAbilityButton"));   // 0x005fb468
        ACP_AbilityButton[1] = (CButtonWnd*)GetChildItem(CXStr("ACP_SecondAbilityButton"));   // 0x005fb450
        ACP_AbilityButton[2] = (CButtonWnd*)GetChildItem(CXStr("ACP_ThirdAbilityButton"));   // 0x005fb438
        ACP_AbilityButton[3] = (CButtonWnd*)GetChildItem(CXStr("ACP_FourthAbilityButton"));   // 0x005fb420
        {
            CInvSlot* s = (CInvSlot*)(g_pInvSlotMgr->FindInvSlot(13)); // 0x0063d6b4; 0x00423010
            MeleeAttackButton->ButtonTemplate.NormalDecal = s->TextureAnimation;
            MeleeAttackButton->ButtonTemplate.PressedDecal = s->TextureAnimation;
            MeleeAttackButton->ButtonTemplate.PressedFlybyDecal = s->TextureAnimation;
            MeleeAttackButton->ButtonTemplate.FlybyDecal = s->TextureAnimation;
        }
        {
            CInvSlot* s = (CInvSlot*)(g_pInvSlotMgr->FindInvSlot(11)); // 0x0063d6b4; 0x00423010
            RangeAttackButton->ButtonTemplate.NormalDecal = s->TextureAnimation;
            RangeAttackButton->ButtonTemplate.PressedDecal = s->TextureAnimation;
            RangeAttackButton->ButtonTemplate.FlybyDecal = s->TextureAnimation;
            RangeAttackButton->ButtonTemplate.PressedFlybyDecal = s->TextureAnimation;
        }
        SelectedSkill = -1;
        ActionsSocialsPage = (CPageWnd*)GetChildItem(CXStr("ActionsSocialsPage"));   // 0x005fb40c
        SocialPageRightButton = (CButtonWnd*)GetChildItem(CXStr("ASP_SocialPageRightButton"));   // 0x005fb3f0
        SocialPageLeftButton = (CButtonWnd*)GetChildItem(CXStr("ASP_SocialPageLeftButton"));   // 0x005fb3d4
        CurrentSocialPageLabel = (CLabel*)GetChildItem(CXStr("ASP_CurrentSocialPageLabel"));   // 0x005fb3b8
        for (int i = 0; i < 12; i++) {
            char buf[0x100];
            sprintf(buf, "ASP_SocialButton%d", i + 1);  // 0x005c5f6c; 0x005fb3a4
            SocialButton[i] = (CXWnd*)GetChildItem(CXStr(buf));
        }
        Unknown1E0 = -1;
        Activated = 0;
        g_pSkillsSelectWnd->OwnerWnd = this;
        LastProcessTime = g_pDisplay->GameTimeMs;
    }
}
