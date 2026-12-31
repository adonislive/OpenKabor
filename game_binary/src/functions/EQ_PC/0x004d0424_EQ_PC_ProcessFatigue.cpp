#include "EQMisc.h"   // passed_solo, passed_tutorial, g_IsTrader
extern "C" unsigned char g_0x0079856c[];   // container of the data around 0x0079856c
extern short g_0x0063dea4; // HungerThirst_related
// 0x004d0424 EQ_PC_ProcessFatigue

extern "C" char  g_0x00798560;   // passed_solo (EQMisc.h)

#include "EQ_PC.h"
#include "EQPlayer.h"
#include "EQPMInfo.h"
// 0x004d0424

void EQ_PC::ProcessFatigue()
{
    char value;

    if (passed_solo != 0 || passed_tutorial != 0) {
        Fatigue = 0;
        return;
    }
    if (Hunger != 0 && Thirst != 0 && g_RunMode != 1 &&   // 0x0079856d
        (value = (char)SpawnInfo->ActorInfo->BodyEnvironment) != 5 &&
        value != 6 && value != 7 &&
        value != 9 && value != 10 && value != 8)
        goto LAB_514;
    if (Hunger == 0 || Thirst == 0) {
        SetFatigue(Fatigue + 1);
    }
    if (g_RunMode == 1 && SpawnInfo->MovementSpeed != 0.0f) {   // 0x0079856d
        SetFatigue(Fatigue + 1);
    }
    value = (char)SpawnInfo->ActorInfo->BodyEnvironment;
    if (value == 5 || value == 6 || value == 7 ||
        value == 9 || value == 10 || value == 8) {
        SetFatigue(Fatigue + 1);
    }
LAB_514:
    value = Fatigue;
    if (value == g_0x0063dea4 && Hunger > 0 && Thirst > 0) {
        if (value > 10)
            SetFatigue(value - 10);
        else
            SetFatigue(0);
    }
    g_0x0063dea4 = (short)Fatigue;
}
