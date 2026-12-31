#include "EqSoundManager.h"
#include "Packets.h"   // the message records this file sends
#include "rdplib.h"   // g_world / g_rdp (rdplib's globals block)
#include "CDisplay.h"
#include "CBankWnd.h"
#include "CTradeWnd.h"
#include "CCursorAttachment.h"
#include "EQ_PC.h"
#include <stdlib.h>  // abs (the real C runtime header)
#include <math.h>  // pow (the real C runtime header)
extern const double g_0x005e8618;   // 0x005e8618 .rdata 10.0 (const: the binary holds it in .rdata; shared with 0x004b7bfc, 0x004b961b, 0x0054e6ac; defined in AltAdvManager_data.cpp)
// 0x00530fd3 CEverQuest_MoveMoney
// a merged bare-constant `return 0` shared by multiple gate feeders SINKS to
// the function bottom (forcing near jumps, +9B) when the gates use COMPOUND `||`/`&&`
// conditions; SPLITTING each compound gate into separate simple `if (cond) return 0;`
// (and nesting the `&&` gates) pins the merged return-0 MID (the amount test falls through
// into it). Final byte: assign msg.amt LAST so srcLoc/destLoc field temps take EDI.
extern "C" int g_0x007952fc;   // g_world (rdplib.h; its globals block says why the type stays)

extern "C" int send_message(int, int, int, int, int);  // 0x0054e51a; send_message



#include "CEverQuest.h"
int CEverQuest::MoveMoney(int sourceLocation, int destinationLocation,
                           int sourceCurrencyType, int destinationCurrencyType,
                           int amount, bool bypassCursorCheck)   // 0x00530fd3
{
    int* sourceMoneyPtr;
    int* destMoneyPtr;
    int conversionRateInt;
    int conversionRate;
    int diff;
    int cur;
    moveMoney msg;   // message 0x412D

    if (amount == 0)
        return 0;
    if (g_pCharInfo == 0)
        return 0;
    sourceMoneyPtr = 0;
    diff = destinationCurrencyType - sourceCurrencyType;
    destMoneyPtr = 0;
    conversionRateInt = abs(destinationCurrencyType - sourceCurrencyType);  // 0x005c7180
    conversionRate = (int)pow(g_0x005e8618, (double)conversionRateInt);  // 0x005ca079
    if (conversionRate != 1) {
        if (g_pBankWnd->Activated == 0)   // 0x0063d654
            return 0;
    }

    if (sourceLocation == 0) {
        switch (sourceCurrencyType) {
        case 0: sourceMoneyPtr = &g_pCharInfo->CursorPlatinum; break;
        case 1: sourceMoneyPtr = &g_pCharInfo->CursorGold; break;
        case 2: sourceMoneyPtr = &g_pCharInfo->CursorSilver; break;
        case 3: sourceMoneyPtr = &g_pCharInfo->CursorCopper; break;
        }
    }
    else if (sourceLocation == 1) {
        switch (sourceCurrencyType) {
        case 0: sourceMoneyPtr = &g_pCharInfo->Platinum; break;
        case 1: sourceMoneyPtr = &g_pCharInfo->Gold; break;
        case 2: sourceMoneyPtr = &g_pCharInfo->Silver; break;
        case 3: sourceMoneyPtr = &g_pCharInfo->Copper; break;
        }
    }
    else if (sourceLocation == 2) {
        switch (sourceCurrencyType) {
        case 0: sourceMoneyPtr = &g_pCharInfo->BankPlatinum; break;
        case 1: sourceMoneyPtr = &g_pCharInfo->BankGold; break;
        case 2: sourceMoneyPtr = &g_pCharInfo->BankSilver; break;
        case 3: sourceMoneyPtr = &g_pCharInfo->BankCopper; break;
        }
    }
    else if (sourceLocation == 3) {
        switch (sourceCurrencyType) {
        case 0: sourceMoneyPtr = &g_pTradeWnd->MyMoneyAmount[0]; break;
        case 1: sourceMoneyPtr = &g_pTradeWnd->MyMoneyAmount[1]; break;
        case 2: sourceMoneyPtr = &g_pTradeWnd->MyMoneyAmount[2]; break;
        case 3: sourceMoneyPtr = &g_pTradeWnd->MyMoneyAmount[3]; break;
        }
    }

    if (destinationLocation == 0) {
        if (!bypassCursorCheck) {
            if (g_pCursorAttachment->IsOkToActivate(3) == 0) // 0x00419444
                return 0;
        }
        g_pEqSoundManager->WavePlay(0x8a, 0); // 0x004d518b
        switch (destinationCurrencyType) {
        case 0: destMoneyPtr = &g_pCharInfo->CursorPlatinum; break;
        case 1: destMoneyPtr = &g_pCharInfo->CursorGold; break;
        case 2: destMoneyPtr = &g_pCharInfo->CursorSilver; break;
        case 3: destMoneyPtr = &g_pCharInfo->CursorCopper; break;
        }
    }
    else if (destinationLocation == 1) {
        switch (destinationCurrencyType) {
        case 0: destMoneyPtr = &g_pCharInfo->Platinum; break;
        case 1: destMoneyPtr = &g_pCharInfo->Gold; break;
        case 2: destMoneyPtr = &g_pCharInfo->Silver; break;
        case 3: destMoneyPtr = &g_pCharInfo->Copper; break;
        }
    }
    else if (destinationLocation == 2) {
        switch (destinationCurrencyType) {
        case 0: destMoneyPtr = &g_pCharInfo->BankPlatinum; break;
        case 1: destMoneyPtr = &g_pCharInfo->BankGold; break;
        case 2: destMoneyPtr = &g_pCharInfo->BankSilver; break;
        case 3: destMoneyPtr = &g_pCharInfo->BankCopper; break;
        }
    }
    else if (destinationLocation == 3) {
        switch (destinationCurrencyType) {
        case 0: destMoneyPtr = &g_pTradeWnd->MyMoneyAmount[0]; break;
        case 1: destMoneyPtr = &g_pTradeWnd->MyMoneyAmount[1]; break;
        case 2: destMoneyPtr = &g_pTradeWnd->MyMoneyAmount[2]; break;
        case 3: destMoneyPtr = &g_pTradeWnd->MyMoneyAmount[3]; break;
        }
    }

    if (sourceMoneyPtr == 0)
        return 0;
    if (sourceMoneyPtr == destMoneyPtr)
        return 0;
    cur = *sourceMoneyPtr;
    if (amount > cur)
        return 0;

    if (destMoneyPtr == 0) {
        *sourceMoneyPtr = cur - amount;
    }
    else if (diff >= 0) {
        *sourceMoneyPtr = cur - amount;
        *destMoneyPtr = *destMoneyPtr + conversionRate * amount;
    }
    else {
        int adjustedAmount = amount - amount % conversionRate;
        *sourceMoneyPtr = cur - adjustedAmount;
        *destMoneyPtr = *destMoneyPtr + adjustedAmount / conversionRate;
        if (sourceLocation == 0 && g_pCursorAttachment->AttachType == 3)
            g_pCursorAttachment->Quantity = *sourceMoneyPtr;
    }

    switch (sourceCurrencyType) {
    case 0: sourceCurrencyType = 3; break;
    case 1: sourceCurrencyType = 2; break;
    case 2: sourceCurrencyType = 1; break;
    case 3: sourceCurrencyType = 0; break;
    }
    switch (destinationCurrencyType) {
    case 0: destinationCurrencyType = 3; break;
    case 1: destinationCurrencyType = 2; break;
    case 2: destinationCurrencyType = 1; break;
    case 3: destinationCurrencyType = 0; break;
    }

    if (0 < amount) {
        msg.from = sourceLocation;
        msg.to = destinationLocation;
        msg.typeFrom = sourceCurrencyType;
        msg.typeTo = destinationCurrencyType;
        msg.amt = amount;
        send_message((int)&g_world, OP_MoveCoin, (int)&msg, sizeof(msg), 1);   // 0x0054e51a
    }

    g_pDisplay->CursorMoneyType = 0;
    if (g_pCharInfo->CursorPlatinum > 0)
        g_pDisplay->CursorMoneyType = 1;
    else if (g_pCharInfo->CursorGold > 0)
        g_pDisplay->CursorMoneyType = 2;
    else if (g_pCharInfo->CursorSilver > 0)
        g_pDisplay->CursorMoneyType = 3;
    else if (g_pCharInfo->CursorCopper > 0)
        g_pDisplay->CursorMoneyType = 4;
    return 1;
}
