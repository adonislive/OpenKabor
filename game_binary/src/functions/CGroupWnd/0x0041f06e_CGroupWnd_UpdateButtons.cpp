#include "EQ_PC.h"
// 0x0041f06e CGroupWnd_UpdateButtons
extern "C" int compareStrings(char* a, char* b);   // 0x00404de7
#include "CXWnd.h"
#include "CGroupWnd.h"
#include "EQPlayer.h"
#include "EQPMInfo.h"
#include "EQMisc.h"   // g_GroupNames, g_GroupLeader
extern "C" char g_0x0079140c[64];   // g_GroupLeader (EQMisc.h)
void CGroupWnd::UpdateButtons()   // 0x0041f06e
{
    int zero = 0;
    CXWnd* followButton = FollowButton;
    char* names = g_GroupNames[0];
    if (followButton != 0
        && (int)DeclineButton != 0
        && (int)InviteButton != 0
        && (int)DisbandButton != 0) {
        if (IsInvited != 0) {
            followButton->Show(1, 1); // 0x00572310
            DeclineButton->Show(1, 1); // 0x00572310
            InviteButton->Show(0, 1); // 0x00572310
            DisbandButton->Show(0, 1); // 0x00572310
        } else {
            followButton->Show(0, 1); // 0x00572310
            DeclineButton->Show(0, 1); // 0x00572310
            InviteButton->Show(1, 1); // 0x00572310
            DisbandButton->Show(1, 1); // 0x00572310
        }
        DisbandButton->IsEnabled = (g_GroupLeader[0] != 0);
        InviteButton->IsEnabled = 0;
        EQPlayer* target = g_pTarget;
        if (target != 0 && (char)(target)->Type == 0 && target != g_pSelf) {
            if (g_GroupLeader[0] == 0) {
LAB_172:
                InviteButton->IsEnabled = 1;
            } else {
                if (compareStrings(g_GroupLeader, g_pCharInfo->Name) == 0) {   // 0x00404de7
                    int p = (int)names;
                    while (p < (int)names + 0x140) {
                        if (*(char*)p == 0) goto LAB_172;
                        p += 0x40;
                    }
                }
            }
        }
    }

    int i = 0;
    do {
        char petFlag = 0;
        if (g_GroupNames[i][0] != 0) {
            int value = *(int*)(0x7913f8 + i * 4);   // g_GroupMembers[i]: the literal is kept on purpose, both symbol forms moved bytes (measured)
            if (value != 0) {
                value = (int)((EQPlayer*)value)->ActorInfo;
                if (value != 0) {
                    unsigned short petId = (unsigned short)((EQPMInfo*)value)->PetID;
                    if (petId != 0xffff) {
                        if (petId > 0 && petId < 5000) value = (int)g_EntityArray[(unsigned int)petId];
                        else value = 0;
                        if (value != 0) petFlag = 1;
                    }
                }
            }
        }
        if (PetGauge[i] != 0) {
            int showGauge;
            if (petFlag && ShowPets != 0)
                showGauge = 1;
            else
                showGauge = 0;
            PetGauge[i]->Show((char)showGauge, 1); // 0x00572310
        }
        i++;
    } while (i < 5);
}
