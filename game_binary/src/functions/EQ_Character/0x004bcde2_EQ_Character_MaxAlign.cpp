extern int g_0x00606534[];  // a table (17 ints to the next named address)

// 0x004bcde2 EQ_Character_MaxAlign
#include "EQ_Character.h"
// 0x004bcde2
int EQ_Character::MaxAlign(unsigned char deityChoice)
{
    return g_0x00606534[deityChoice];
}
