#include "ServerList.h"
#include "TextStyles.h"

// 0x10026df0 -- shows text in the line for messages, with "Connect Status:" in front if connecting is true, else with the account's expansions
void __cdecl showServerMessage(const wchar_t *text, bool connecting)
{
    clearServerMessage();
    if (connecting)
        text_draw(screenSurface, 0x74, 0x16a, TEXTCOLOR_WHITE, eqText.strings[CONNECT_STATUS], TEXTSIZE_NORMAL, 0);   // 0x1005e1b0, 0x1007ff60
    else if (accountExpansions != 0)   // 0x101e6e20
        showExpansionStatus();
    button_text(serverMessageLine, TEXTCOLOR_LAVENDER, text, TEXTSIZE_NORMAL, 0);   // 0x101e6d10
}
