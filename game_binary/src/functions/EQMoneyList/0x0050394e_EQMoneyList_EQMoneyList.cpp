// 0x0050394e EQMoneyList::EQMoneyList
// Mac __ZN11EQMoneyListC1Ev, PPC __ct__11EQMoneyListFv, MMOBUGS the same; the old file name was EQMoneyList_ctor.
#include "EQMoneyList.h"

extern "C" char* __cdecl strcpy(char*, const char*);  // 0x005c63c0 _strcpy (the library_names.h prototype)

EQMoneyList::EQMoneyList()
{
    EQMoneyList* head = top;  // top 0x007f94a0
    if (head == 0) {
        top = this;  // top 0x007f94a0
        next = 0;
        prev = 0;
    } else {
        head->prev = this;
        next = top;  // top 0x007f94a0
        prev = 0;
        top = this;  // top 0x007f94a0
    }
    posX = 0.0f;
    posY = 20.0f;
    posZ = 0.0f;
    heading = 0.0f;
    pitch = 0.0f;
    roll = 0.0f;
    strcpy(actorDefName, "SWORD_ACTORDEF");  // 0x00609ae8
    copper = 0;
    silver = 0;
    gold = 0;
    platinum = 0;
    moneyID = 0;
    totalCoins = 0;
    actorInstance = 0;
}
