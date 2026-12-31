extern "C" unsigned char g_0x007f67f8[];   // container of the data around 0x007f67f8
#include "CSocialEditWnd.h"
#include "CActionsWnd.h"
#include "CButtonWnd.h"
// 0x00402b44 CActionsWnd_UpdateButtonText

#include "SkillManager.h"
extern "C" short g_0x007d0264[4];
extern "C" short g_0x007d026c[6];
#include "EQMisc.h"   // EQSOCIAL, g_Socials

#include "CXStr.h"



#include "StringTable.h"

#include "CEverQuest.h"


#pragma optimize("y", off)
void CActionsWnd::UpdateButtonText()   // 0x00402b44
{
    short* p = &g_AbilityList[0];
    int k = 0;

    while ((int)p < (int)&g_AbilityList[6]) {
        short code = *p;
        if (code != (short)0xffff) {
            if (code > 0x64) {
                if (code == 0x6f) {
                    AAP_AbilityButton[k]->SetWindowTextA(CXStr((const char*)(g_pEverQuest->GetInnateDesc(11)))); // 0x00530118
                } else if (code == 0x6b) {
                    AAP_AbilityButton[k]->SetWindowTextA(CXStr((const char*)(g_pEverQuest->GetInnateDesc(7)))); // 0x00530118
                } else if (code == 0x69) {
                    AAP_AbilityButton[k]->SetWindowTextA(CXStr((const char*)(g_pEverQuest->GetInnateDesc(5)))); // 0x00530118
                }
            } else {
                AAP_AbilityButton[k]->SetWindowTextA(CXStr((const char*)((int)g_pStringTable->getString(SkillDict[code]->nName, 0)))); // 0x007f9490; 0x00550efe
            }
        }
        k++;
        p++;
    }

    p = &g_DoAbilityList[0];
    k = 0;
    while ((int)p < (int)&g_AbilityList[0]) {   // the end of g_DoAbilityList (g_AbilityList follows it), left on purpose (measured): ended as &g_DoAbilityList[4] the function is 6 bytes shorter
        short code = *p;
        if (code != (short)0xffff) {
            if (code > 0x64) {
                if (code == 0x6f) {
                    ACP_AbilityButton[k]->SetWindowTextA(CXStr((const char*)(g_pEverQuest->GetInnateDesc(11)))); // 0x00530118
                } else if (code == 0x6b) {
                    ACP_AbilityButton[k]->SetWindowTextA(CXStr((const char*)(g_pEverQuest->GetInnateDesc(7)))); // 0x00530118
                } else if (code == 0x69) {
                    ACP_AbilityButton[k]->SetWindowTextA(CXStr((const char*)(g_pEverQuest->GetInnateDesc(5)))); // 0x00530118
                }
            } else {
                ACP_AbilityButton[k]->SetWindowTextA(CXStr((const char*)((int)g_pStringTable->getString(SkillDict[code]->nName, 0)))); // 0x007f9490; 0x00550efe
            }
        }
        k++;
        p++;
    }

    int i = 0;
    do {
        SocialButton[i]->SetWindowTextA(CXStr(g_Socials[(int)g_SocialPage * 12 + i].Name));   // 0x007f67f9
        SocialButton[i]->TextColor = g_pSocialEditWnd->GetSocialTextColor((char)g_Socials[(int)g_SocialPage * 12 + i].Color); // 0x007f67f9; 0x004330d3
        i++;
    } while (i < 12);
}
#pragma optimize("y", on)
