#include "CSkillsSelectWnd.h"
#include "CActionsWnd.h"

// 0x00403580 CActionsWnd_AbilitiesPageActivate
// Our descriptive name: SetSkillTypesForAbilitiesPage. It calls CSkillsSelectWnd::SetTypesToDisplay(3) 0x004325c0: every usable skill, timed or not. AbilitiesPageActivate is MMOBUGS's name (EQClasses.cpp).
// 0x00403580
int CActionsWnd::AbilitiesPageActivate()   // 0x00403580
{ g_pSkillsSelectWnd->SetTypesToDisplay(3); return 0; } // 0x004325c0
