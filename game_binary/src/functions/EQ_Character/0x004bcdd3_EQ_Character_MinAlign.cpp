extern int g_0x006064f0[];  // a table (17 ints to the next named address)

// 0x004bcdd3 EQ_Character_MinAlign
#include "EQ_Character.h"
// 0x004bcdd3
int EQ_Character::MinAlign(unsigned char deityChoice)
{
    return g_0x006064f0[deityChoice];
}
