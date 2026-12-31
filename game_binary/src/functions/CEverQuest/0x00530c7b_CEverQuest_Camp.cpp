#include "EQPlayer.h"
#include "Packets.h"   // the constants this file now names
#include "rdplib.h"   // g_world / g_rdp (rdplib's globals block)
extern "C" int g_0x007952fc;   // g_world (rdplib.h; its globals block says why the type stays)
#include "EQ_PC.h"
extern "C" unsigned char g_0x0079875c[];   // container of the data around 0x0079875c
extern "C" int g_0x00798738; // best guess: CampingInProgress (the C name 0x00530829 defines -- SH)
extern int g_0x0079873c; // best guess: g_campingTimeRemaining
extern int g_0x00798744;
extern int g_0x007f95bc; // best guess: CampToDesktopBoolean
// 0x00530c7b CEverQuest_Camp
extern "C" void __cdecl send_message(int, int, void*, int, int);   // 0x0054e51a
#include "EQMisc.h"   // EqGetTime 0x004f35e0


#include "StringTable.h"

#include "CEverQuest.h"
#include "EQ_Character.h"
#include "EQPMInfo.h"
void CEverQuest::Camp()   // 0x00530c7b
{
    int zero = 0;
    int text;
    if ((char)g_pSelf->StandingState == 0x66)
        return;
    if (g_CampingInProgress != zero) {   // 0x00798738
        g_CampingInProgress = zero;   // 0x00798738
        g_0x007f95bc = zero;
        text = (int)(int)g_pStringTable->getString(STR_CAMP_ABANDON, (bool*)(zero)); // 0x007f9490; 0x00550efe
        goto print_error;
    }
    if ((short)g_pCharInfo->TotalSpellAffects(0x1f, 1, (short*)(zero)) != 0) { // 0x004c6b6d
        text = (int)(int)g_pStringTable->getString(STR_NOT_IN_CONTROL, (bool*)(zero)); // 0x007f9490; 0x00550efe
        goto print_error;
    }
    if ((char)g_pSelf->StandingState != 0x6e) {
        text = (int)(int)g_pStringTable->getString(STR_YOU_MUST_BE_SITTING_TO_PREPARE, (bool*)(zero)); // 0x007f9490; 0x00550efe
        goto print_error;
    }
    {
        EQPMInfo* actor = g_pSelf->ActorInfo;
        if (actor != (EQPMInfo*)zero && (int)(actor)->Mount != zero) {
            text = (int)(int)g_pStringTable->getString(STR_YOU_MUST_DISMOUNT_AND_BE_SITTING, (bool*)(zero)); // 0x007f9490; 0x00550efe
            goto print_error;
        }
    }
    if (g_0x007f95bc != zero) {
        send_message((int)&g_world, OP_Camp, (void*)&g_0x007f95bc, 4, 1);   // 0x0054e51a
    } else {
        send_message((int)&g_world, OP_Camp, (void*)zero, zero, 1);   // 0x0054e51a
    }
    {
        int curTime = EqGetTime();
        g_CampStartTime = curTime;   // 0x0079873c
        g_CampingInProgress = curTime + 0x7530;   // 0x00798738
        short hpCur = (short)g_pSelf->HpCurrent;
        *(char*)&g_0x00798744 = 1;
        (*(short*)((unsigned char*)&g_0x0079875c + 0x0)) = hpCur;   // 0x0079875c, left by address on purpose: only written, never read in our code, so it has no name
        g_pEverQuest->dsp_chat( (char*)(// 0x005380fd
            (int)(int)g_pStringTable->getString(STR_IT_WILL_TAKE_YOU_ABOUT_30, (bool*)((char*)((char*)((char*)((char*)((char*)((char*)((char*)((char*)((char*)((char*)((char*)((char*)(zero)))))))))))))))); // 0x007f9490; 0x00550efe
    }
    return;
print_error:
    this->dsp_chat((char*)(text)); // 0x005380fd
}
