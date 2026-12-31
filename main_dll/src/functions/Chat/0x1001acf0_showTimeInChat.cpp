#include "Chat.h"

// 0x1001acf0 -- shows date and time in the chat
void __cdecl showTimeInChat()
{
    time_t when;
    wchar_t date[0x80];
    wchar_t line[0x80];

    when = time(0);
    wcsftime(date, 0x80, eqText.strings[TIME_STAMP], localtime(&when));   // 0x1007ff60
    swprintf(line, L"%s\n", date);
    SisaChatText(line, getConfigFileReader(true, "eqfecfg.cfg")->language, CHATTEXT_NOTE);
}
