#include "CXWnd.h"
#include "CActionsWnd.h"

// 0x00402e45 CActionsWnd_KeyMapUpdated
// Our descriptive name: KeyMapUpdated_UpdateActionWindowKeyTooltips. It sets the key tooltips of the four page tabs, the main page's buttons and the melee attack button; CDisplay::KeyMapUpdated 0x004a7ca5 calls it. KeyMapUpdated is the name in Mac, PPC and MMOBUGS's list (EQClasses.cpp).
// One call pattern: PUSH [global2], MOV ECX,[ESI+off], PUSH [global1], CALL SetKeyTooltip

extern "C" int g_0x007cd86c, g_0x007cd950, g_0x007cd954, g_0x007cd958, g_0x007cd95c;
extern "C" int g_0x007cd960, g_0x007cd964, g_0x007cd968, g_0x007cd96c, g_0x007cd970, g_0x007cd974;
extern "C" int g_0x007cdc6c, g_0x007cdd50, g_0x007cdd54, g_0x007cdd58, g_0x007cdd5c;
extern "C" int g_0x007cdd60, g_0x007cdd64, g_0x007cdd68, g_0x007cdd6c, g_0x007cdd70, g_0x007cdd74;



void CActionsWnd::KeyMapUpdated()   // 0x00402e45
{
    ((CXWnd*)ActionsMainPage)->SetKeyTooltip(g_0x007cd95c, g_0x007cdd5c);
    ((CXWnd*)ActionsAbilitiesPage)->SetKeyTooltip(g_0x007cd950, g_0x007cdd50);
    ((CXWnd*)ActionsCombatPage)->SetKeyTooltip(g_0x007cd954, g_0x007cdd54);
    ((CXWnd*)ActionsSocialsPage)->SetKeyTooltip(g_0x007cd958, g_0x007cdd58);
    ((CXWnd*)WhoButton)->SetKeyTooltip(g_0x007cd960, g_0x007cdd60);
    ((CXWnd*)InviteButton)->SetKeyTooltip(g_0x007cd964, g_0x007cdd64);
    ((CXWnd*)FollowButton)->SetKeyTooltip(g_0x007cd964, g_0x007cdd64);
    ((CXWnd*)DisbandButton)->SetKeyTooltip(g_0x007cd968, g_0x007cdd68);
    ((CXWnd*)CampButton)->SetKeyTooltip(g_0x007cd96c, g_0x007cdd6c);
    ((CXWnd*)SitButton)->SetKeyTooltip(g_0x007cd970, g_0x007cdd70);
    ((CXWnd*)StandButton)->SetKeyTooltip(g_0x007cd970, g_0x007cdd70);
    ((CXWnd*)RunButton)->SetKeyTooltip(g_0x007cd974, g_0x007cdd74);
    ((CXWnd*)WalkButton)->SetKeyTooltip(g_0x007cd974, g_0x007cdd74);
    ((CXWnd*)MeleeAttackButton)->SetKeyTooltip(g_0x007cd86c, g_0x007cdc6c);
}
