
// 0x004ef6c7 CostToTrain
// Fix: force FPU order with temp variable

extern "C" float g_0x005e577c;

#include "EQ_PC.h"
int __cdecl CostToTrain(EQ_PC* character, int isTrainer, float costMultiplier, int skillIndex)   // 0x004ef6c7
{
    int value;
    if (isTrainer != 0) {
        value = (int)character->Languages[skillIndex] - 10;
    } else {
        if (character->HasSkill(skillIndex)) { // 0x004b9f08
            value = (int)character->Skills[skillIndex] - 10;
        } else {
            value = 0;
        }
    }
    if (value < 0)
        value = 0;
    int cubed = value * value * value;
    float temp = (float)cubed * costMultiplier;
    return (int)(temp * g_0x005e577c);
}
