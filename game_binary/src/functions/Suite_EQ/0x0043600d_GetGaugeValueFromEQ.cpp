// 0x0043600d GetGaugeValueFromEQ
// Our code's name, which ranks first; MMOBUGS's eqgame.h:221 (__GetGaugeValueFromEQ, at this address), Mac
// (__Z19GetGaugeValueFromEQiP5CXStr) and PPC (GetGaugeValueFromEQ__FiP5CXStr) agree. Zeal calls this address
// fn_GetGaugeLabelFromGame (game_functions.h:21). The file was fn_GetGaugeLabelFromEQ. It returns a gauge's value and
// writes its text. One of the Suite_EQ module's free functions.
#include "Mp3Manager.h"
#include "EqSoundManager.h"
extern const float g_0x005e5ba4;   // 0x005e5ba4 .rdata 0.001f (const: the binary holds it in .rdata; shared with EQ_ItemData 0x0044fe20; defined in CSpellBookWnd_data.cpp)
extern const double g_0x005e6f50;   // 0x005e6f50 .rdata 3.03031 (const; defined in CSpellBookWnd_data.cpp)
#include "CSpellBookWnd.h"
#include "CXStr.h"
#include "EQ_Character.h"
#include "CEverQuest.h"
#include "EQPlayer.h"
#include "EQ_PC.h"   // the real class
#include "EQPMInfo.h"
#include "EQMisc.h"   // g_GroupNames, g_GroupIsValidList

extern "C" {
    __declspec(selectany) char   g_0x005fc66c[4] = {0x25,0x73,0x00,0x00};
    extern char   g_0x0062ffe0;   // defined in EQ_Main_data.cpp

}
unsigned int __cdecl GetSpellCastingTime();   // definer's C++ declaration; 0x00435f28

extern "C" unsigned int __cdecl GetGaugeValueFromEQ(int gaugeType, void *outText)   // 0x0043600d
{
    int result = -2;
    float curF;
    float curF1;
    int e;
    EQPlayer* e2;
    unsigned short w;
    unsigned short w2;
    int id;
    int idx;
    EQPlayer* s;
    unsigned char cls;
    short mm;
    char* np;
    int r2;

    switch (gaugeType) {
    case 1:
        if (!g_pCharInfo) goto done;
        if (!g_pSelf) goto done;
        curF1 = (float)(g_pCharInfo)->Cur_HP(g_pSelf->Type); // 0x004b912f
        result = (int)(curF1 / ((float)(g_pCharInfo)->Max_HP(g_pSelf->Type) * g_0x005e5ba4)); // 0x004b92ec
        s = g_pSelf;
        if ((unsigned char)(s)->LastName[0])
            ((CXStr*)(outText))->PrintString("%s\n%s", s->Name, s->LastName); // 0x00578110; 0x005fe6e8
        else
            ((CXStr*)(outText))->PrintString((const char*)&g_0x005fc66c, s->Name); // 0x00578110
        break;

    case 2:
        if (!g_pCharInfo) goto done;
        curF = (float)(g_pCharInfo)->Cur_Mana(); // 0x004b9450
        mm = g_pCharInfo->Max_Mana(); // 0x004b9483
        if ((float)mm > 0.0f) {   // 0x005e6f4c
            result = (int)(curF / ((float)mm * g_0x005e5ba4));
        } else {
            result = -1;
            if (!g_pSelf) goto done;
            cls = g_pSelf->Class;
            if (cls < 2) goto done;
            if (cls > 6 && cls != CLASS_BARD) {
                if (cls <= 9) goto done;
                if (cls > 0xf) goto done;
            }
            result = 0;
        }
        break;

    case 3:
        if (!g_pCharInfo) goto done;
        if ((float)(signed char)g_pCharInfo->Fatigue > 0.0f)   // 0x005e6f4c
            result = 1000 - (int)((float)(signed char)g_pCharInfo->Fatigue * 10.0f);   // 0x005e6f58
        else
            result = 1000;
        break;

    case 4:
        if (!g_pCharInfo) goto done;
        e = (int)g_pCharInfo->Experience;
        result = (int)((double)(unsigned int)e * g_0x005e6f50);
        break;
    case 5:
        if (!g_pCharInfo) goto done;
        e = g_pCharInfo->AlternateAdvancementExperience;
        result = (int)((double)(unsigned int)e * g_0x005e6f50);
        break;

    case 6:
        e = (int)g_pTarget;
        if (!e) { result = -1; break; }
        if (((EQPlayer*)e)->Type > 1)
            result = -3;
        else
            result = (int)((float)((EQPlayer*)e)->HpCurrent / ((float)((EQPlayer*)e)->HpMax * g_0x005e5ba4));
        ((CXStr*)(outText))->operator=(g_pEverQuest->trimName(((EQPlayer*)e)->Name)); // 0x00537d39 ; 0x00576190
        break;

    case 7:
        result = GetSpellCastingTime();   // 0x00435f28
        break;

    case 9:
        result = g_pSpellBookWnd->GetSpellMemTicksLeft(); // 0x0063d64c; 0x00434c05
        break;

    case 10:
        result = g_pSpellBookWnd->GetSpellScribeTicksLeft(); // 0x0063d64c; 0x004350b9
        break;

    case 8:
        idx = (g_pCharInfo->*(short (EQ_PC::*)())&EQ_PC::MaxAirSupply)();   // 0x004d064f (definer returns int; the caller's short kept)
        result = ((short)g_pCharInfo->AirSupply * 1000) / idx;
        break;

    case 0x10:
        ((CXStr*)(outText))->operator=(&g_0x0062ffe0); // 0x00576190
        result = -3;
        e = (int)g_pCharInfo->SpawnInfo;
        if (!e) goto done;
        e = (int)((EQPlayer*)e)->ActorInfo;
        if (!e) goto done;
        w = (unsigned short)((EQPMInfo*)e)->PetID;
        if (w == 0xffff) goto done;
        if (w <= 0 || w >= 5000) goto LAB_436344;
        id = w;
        goto LAB_43633b;

    case 0x11: case 0x12: case 0x13: case 0x14: case 0x15:
        result = -3;
        idx = gaugeType - 0x11;
        ((CXStr*)(outText))->operator=(&g_0x0062ffe0); // 0x00576190
        if (g_GroupNames[idx][0] == 0) goto done;   // 0x007912b5
        e = (int)g_GroupMembers[idx];
        if (!e) goto done;
        e = (int)((EQPlayer*)e)->ActorInfo;
        if (!e) goto done;
        w2 = (unsigned short)((EQPMInfo*)e)->PetID;
        if ((short)w2 == -1) goto done;
        if (w2 <= 0 || w2 >= 5000) goto LAB_436344;
        id = w2;
LAB_43633b:
        e2 = g_EntityArray[id];
        goto LAB_436346;
LAB_436344:
        e2 = 0;
LAB_436346:
        if (!e2) goto done;
        ((CXStr*)(outText))->operator=(g_pEverQuest->trimName(e2->Name)); // 0x00537d39 ; 0x00576190
        result = e2->HpCurrent * 10;
        break;

    case 0xb: case 0xc: case 0xd: case 0xe: case 0xf:
        idx = gaugeType - 0xb;
        np = g_GroupNames[idx];   // 0x007912b5
        if (g_GroupNames[idx][0] != 0) {   // 0x007912b5
            e = (int)g_GroupMembers[idx];
            if (e)
                result = (int)((float)((EQPlayer*)e)->HpCurrent / ((float)((EQPlayer*)e)->HpMax * g_0x005e5ba4));
            ((CXStr*)(outText))->PrintString((const char*)&g_0x005fc66c, np); // 0x00578110
            break;
        }
        result = -1;
        break;

    case 0x16:
        result = 0;
        if (!g_pEqSoundManager->Mp3Mgr) goto done;
        if (g_pEqSoundManager->Mp3Mgr->GetSongLength() <= 1000) goto done;   // 0x005502d0
        result = g_pEqSoundManager->Mp3Mgr->GetSongLength() / 1000;   // 0x005502d0
        result = g_pEqSoundManager->Mp3Mgr->GetSongPosition() / result;   // 0x005502d8
        break;
    default:
        result = -2;
        break;
    }

    r2 = result;
    if (r2 < -110) r2 = -110;
    else if (r2 > 1000) r2 = 1000;
    result = r2;
done:
    return (unsigned int)result;
}
