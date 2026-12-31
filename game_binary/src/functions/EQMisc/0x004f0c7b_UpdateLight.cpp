#include "EQ_Equipment.h"
#include "EQ_PC.h"

#include "CDisplay.h"
#include "EQPlayer.h"
#include "EQPMInfo.h"

// 0x004f0c7b
void UpdateLight(EQ_PC* characterPtr_)   // 0x004f0c7b (was g_0x004f0c7b taking int, now the Mac / PPC name and type)
{
    EQ_PC* characterPtr = characterPtr_;
    if (characterPtr == 0) return;
    int spawn = (int)characterPtr->SpawnInfo;
    if (spawn == 0) return;
    if ((int)((EQPlayer*)spawn)->ActorInfo == 0) return;

    unsigned char bestIntensity = 0;
    unsigned char bestType = 0;
    unsigned char origLight = ((EQPlayer*)spawn)->LightType;

    EQ_Item** slot = &characterPtr->Inventory[1];   // the 21 worn slots
    int counter = 0x15;
    do {
        EQ_Equipment* item = (EQ_Equipment*)*slot;
        if (item != 0 && item->Type == 0) {
            unsigned char intensity = g_pDisplay->GetIntensity(item->Light); // 0x004af5a1
            if (intensity > bestIntensity) {
                bestIntensity = intensity;
                bestType = item->Light;
            }
        }
        slot++;
        counter--;
    } while (counter != 0);

    slot = &characterPtr->Inventory[22];   // the 8 pack slots
    counter = 8;
    do {
        EQ_Equipment* item = (EQ_Equipment*)*slot;
        if (item != 0 && item->Type == 0) {
            unsigned char intensity = g_pDisplay->GetIntensity(item->Light); // 0x004af5a1
            unsigned char type = item->Light;
            if (type >= 9 && type <= 0xd && type > intensity) {
                bestType = type;
            }
        }
        slot++;
        counter--;
    } while (counter != 0);

    spawn = (int)characterPtr->SpawnInfo;
    if (spawn != 0 && (int)((EQPlayer*)spawn)->ActorInfo != 0 &&
        (char)((EQPlayer*)spawn)->ActorInfo->BodyEnvironment != 0 && bestType > 0 &&
        (bestType <= 2 || bestType == 4 || bestType == 6)) {
        bestType = 0;
    }
    ((EQPlayer*)spawn)->LightType = bestType;
    if (((EQPlayer*)(int)characterPtr->SpawnInfo)->LightType != origLight) {
        g_pDisplay->ChangeLight((EQPlayer*)((int)characterPtr->SpawnInfo)); // 0x004af2a3
    }
}
