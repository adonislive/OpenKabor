#include "Account.h"

// 0x10018620 -- shows text and asks whether to open the web page of the Legends waiting list. Returns true when it was opened: then the program is to
// end
bool __cdecl askToOpenWaitingList(const wchar_t *text)
{
    bool opened;

    opened = false;
    cursorVisible = true;   // 0x1005e174
    if (showConfirmationDialog(screenSurface, text, eqText.strings[LAUNCH_WWW], eqText.strings[SISATEXT_NOBUTTON])) {   // 0x1005e1b0, 0x1007ff60
        if (launchBrowserWithURL(eqText.strings[PREMIUM_WAITING_LIST_WEBPAGE])) {   // 0x1007ff60
            showConfirmationDialog(screenSurface, eqText.strings[PREMIUM_WAITING_LIST_WEBPAGE_LAUNCHED],   // 0x1005e1b0, 0x1007ff60
                                   eqText.strings[SISATEXT_OKBUTTON], 0);   // 0x1007ff60
            opened = true;
        } else {
            _snwprintf(sisaScratchBuffer, 0x20000, eqText.strings[LAUNCH_WWW_FAILED], eqText.strings[PREMIUM_WAITING_LIST_WEBPAGE]);   // 0x101eb590, 0x1007ff60
            sisaScratchBuffer[0x1ffff] = 0;   // 0x101eb590
            showConfirmationDialog(screenSurface, sisaScratchBuffer, eqText.strings[SISATEXT_OKBUTTON], 0);   // 0x1005e1b0, 0x101eb590, 0x1007ff60
        }
    }
    return opened;
}
