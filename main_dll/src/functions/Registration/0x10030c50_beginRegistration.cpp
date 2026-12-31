#include <string.h>
#include <wchar.h>
#include "Account.h"

// 0x10030c50 -- gets ready for registration and billing: empties the registration, loads s989reg.txt and takes the plans from the server's message.
// "Use Game Card" comes after them as the last plan, and the first plan's name is also the one for Legends. Always returns true. Mistakes of the DLL:
// more than 9 plans in the message run over planNames and planPrices, which have 10 places with "Use Game Card"; and when s989reg.txt can't be read,
// regStrings is 0, but the registration and billing screens use it without a test
bool __cdecl beginRegistration()
{
    short i;

    memset(&accountRegistration, 0, sizeof(accountRegistration));   // 0x10292e18
    regStrings = new RegStrings;   // 0x102955a8
    if (!regStrings->loadEntries())   // 0x102955a8
        freeRegStrings();

    planCount = unpack_long();   // 0x10293490
    legendsPlanCount = 1;   // 0x102955a0
    for (i = 0; i < planCount; i++)   // 0x10293490
        wcsncpy(planNames[i], IncommingConvert(unpack_string()), 0x7f);   // 0x10294b74
    for (i = 0; i < planCount; i++)   // 0x10293490
        wcsncpy(planPrices[i], IncommingConvert(unpack_string()), 0x3f);   // 0x10293994
    for (i = 0; i < legendsPlanCount; i++) {   // 0x102955a0
        wcsncpy(legendsPlanNames[i], planNames[i], 0x40);   // 0x10294174, 0x10294b74
        wcsncpy(legendsPlanPrices[i], eqText.strings[PREMIUM_BILLING_PRICE_1M], 0x40);   // 0x10293494, 0x1007ff60
    }
    planCount++;   // 0x10293490; the bytes need it in front of the two copies
    wcscpy(planNames[planCount - 1], eqText.strings[SISATEXT_COUPON]);   // 0x10294b74, 0x10293490, 0x1007ff60
    wcscpy(planPrices[planCount - 1], eqText.strings[SISATEXT_FREE]);   // 0x10293994, 0x10293490, 0x1007ff60
    return true;
}
