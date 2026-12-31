#include "EQPlayer.h"
#include "EQ_PC.h"
#include "CPetInfoWnd.h"
// 0x0042cd31 CPetInfoWnd_Update

#include "Interlocked.h"

#include <ctype.h>  // towupper (the real C runtime header)

#include "CXStr.h"
#include "EQ_Character.h"



#include "StringTable.h"
#include "EQPMInfo.h"




void CPetInfoWnd::Update()   // 0x0042cd31
{
    char hasPet = 0;
    char flag148 = 0;
    char flag13c = 0;
    char flag14c = 0;
    char flag150 = 0;
    char flag140 = 0;
    char flag_n  = 0;

    int zero = 0;

    EQ_PC* ci = g_pCharInfo;
    int p = ((int)ci->SpawnInfo);
    if (p) {
        EQPMInfo* iv = ((EQPlayer*)p)->ActorInfo;
        if (iv) {
            unsigned short uv = (unsigned short)(iv)->PetID;
            if (uv != 0xffff) {
                EQPlayer* spawn;
                if (uv <= 0 || uv >= 0x1388) {
                    spawn = 0;
                } else {
                    spawn = g_EntityArray[uv];
                }
                if (spawn) {
                    hasPet = 1;
                    if (spawn->BodyType == 0x1f) flag148 = 1;   // a body type without a client text (GetBodyTypeDesc names none): stays a number
                    if (spawn->Race == RACE_INVISIBLE_MAN && spawn->Unknown120) {
                        hasPet = 0;
                        flag148 = 0;
                        int abil = ci->GetAbility(0xc3); // 0x004c3fb0
                        if (abil >= 1) { flag14c = 1; flag150 = 1; }
                        if (abil >= 2) { flag13c = 1; }
                        if (abil >= 3) { flag140 = 1; }
                    }
                    if ((char)(spawn)->StandingState == 'n') flag_n = 1;
                }
            }
        }
    }

    if (GuardButton) GuardButton->IsEnabled = (hasPet || flag14c) ? 1 : 0;
    if (AttackButton) AttackButton->IsEnabled = (hasPet || flag13c) ? 1 : 0;
    if (BackButton) BackButton->IsEnabled = (hasPet || flag140) ? 1 : 0;
    if (SitButton) SitButton->IsEnabled = hasPet;
    if (LostButton) LostButton->IsEnabled = (hasPet || flag148) ? 1 : 0;
    if (FollowButton) FollowButton->IsEnabled = (hasPet || flag150) ? 1 : 0;
    if (TauntButton) TauntButton->IsEnabled = hasPet;

    if (SitButton) {
        CXStr str;
        str = g_pStringTable->getString(STR_SIT + (flag_n != 0), (bool*)(zero)); // STR_SIT or STR_STAND (7519); 0x007f9490; 0x00550efe
        str.SetUnicode(zero, ((int (__cdecl*)(unsigned short))towupper)(str.GetUnicode(zero)));  // 0x005c77a2; int result as the original (the real wchar_t result adds movzx); cast kept on purpose (measured): without it the code differs
        SitButton->SetWindowTextA(str);
    }
}
