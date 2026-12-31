#include "EQ_PC.h"

// 0x004f2e27 HandleMoney

extern "C" int __cdecl HandleMoney(EQ_PC* CharInfo, long amountToDeduct)   // 0x004f2e27; (EQ_PC*, long) as Mac and PPC give it
{
    int copperAmount = CharInfo->Copper;
    if (copperAmount +
        (CharInfo->Silver +
        (CharInfo->Gold + CharInfo->Platinum * 10) * 10) * 10 < amountToDeduct) {
        goto fail;
    }
    if (amountToDeduct < 0) {
fail:
        return 0;
    }
    while (copperAmount < amountToDeduct) {
        if (CharInfo->Silver != 0) {
            CharInfo->Silver -= 1;
            CharInfo->Copper = copperAmount + 10;
        } else if (CharInfo->Gold != 0) {
            CharInfo->Silver = 10;
            CharInfo->Gold -= 1;
        } else if (CharInfo->Platinum != 0) {
            CharInfo->Gold = 10;
            CharInfo->Platinum -= 1;
        }
        copperAmount = CharInfo->Copper;
    }
    CharInfo->Copper -= amountToDeduct;
    return 1;
}
