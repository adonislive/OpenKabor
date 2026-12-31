#include "EQPlayer.h"
#include "EQ_Equipment.h"
// 0x004b8ebc EQ_Character_DoLight - real C++

#include "EQ_Character.h"
// 0x004b8ebc

void EQ_Character::DoLight(unsigned char unused)   // unsigned char: Mac, PPC, MMOBUGS's list; was int
{
    unsigned char maxLight = 0;
    EQ_Item** slots = &Inventory[1];
    for (int i = 29; i != 0; i--) {
        EQ_Equipment* item = (EQ_Equipment*)*slots;
        if (item != 0) {
            if (item->Type == 0) {
                unsigned char level = item->Light;
                if (level > maxLight)
                    maxLight = level;
            }
        }
        slots++;
    }
    SpawnInfo->LightType = maxLight;
}
