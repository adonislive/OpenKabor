#include "Chat.h"

// 0x1001a940 -- asks somebody on the waiting list for Legends whether to buy it now. Returns true for yes, false for no or when
// SISAMSG_REQUEST_PREMIUM_INFO isn't answered yet
int __cdecl askToBuyLegends()
{
    wchar_t text[0x400];

    if (!premiumInfo.received)   // 0x10294168
        return 0;
    _snwprintf(text, 0x400, eqText.strings[ON_PREMIUM_WAITING_LIST], premiumInfo.daysLeft);   // 0x1007ff60, 0x10294168
    return showConfirmationDialog(screenSurface, text, eqText.strings[SISATEXT_YESBUTTON], eqText.strings[SISATEXT_NOBUTTON]);   // 0x1005e1b0, 0x1007ff60
}
