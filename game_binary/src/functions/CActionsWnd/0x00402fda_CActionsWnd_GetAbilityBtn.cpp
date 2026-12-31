#include "CActionsWnd.h"

// 0x00402fda CActionsWnd_GetAbilityBtn
// Our descriptive name: getButtonAtIndex. It returns the abilities page's button i (AAP_AbilityButton[i]). GetAbilityBtn is the name in Mac, PPC and MMOBUGS's list (EQClasses.cpp, which also gives the CButtonWnd* return).
CButtonWnd* CActionsWnd::GetAbilityBtn(int i) { return AAP_AbilityButton[i]; }   // 0x00402fda
