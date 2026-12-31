#include "CDisplay.h"

// 0x004a9e6b CDisplay_IsShieldModel
// Our code's name; MMOBUGS's list has IsShield(int) (EQClasses.cpp:3484) in this place, Mac and PPC neither. It returns 1
// for the shield models' IT numbers. The file name and the label had no class (IsShieldModel).
short CDisplay::IsShieldModel(int ITnumber)   // 0x004a9e6b (its caller passes this in ECX)
{
    if (ITnumber >= 0xC8 && ITnumber <= 0xE4) return 1;
    if (ITnumber >= 0x2AF9 && ITnumber <= 0x2B0C) return 1;
    if (ITnumber >= 0x2922 && ITnumber <= 0x2930) return 1;
    if (ITnumber >= 0x29A8 && ITnumber <= 0x29AF) return 1;
    return 0;
}
