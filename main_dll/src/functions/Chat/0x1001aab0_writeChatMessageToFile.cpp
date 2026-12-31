#include "Chat.h"

// 0x1001aab0 -- writes a line with date and time to chat.txt; spaces take the place of the color codes such as <k>
void __cdecl writeChatMessageToFile(const wchar_t *text)
{
    time_t when;
    wchar_t date[0x80];
    wchar_t *copy;
    wchar_t *mark;

    copy = _wcsdup(text);
    mark = wcschr(copy, L'<');
    while (mark != 0 && wcslen(mark) > 3 && mark[2] == L'>') {
        mark[0] = L' ';
        mark[1] = L' ';
        mark[2] = L' ';
        mark = wcschr(mark, L'<');
    }
    when = time(0);
    wcsftime(date, 0x80, eqText.strings[TIME_STAMP], localtime(&when));   // 0x1007ff60
    fwprintf(chatLogFile, L"%s %s\n", date, copy);   // 0x100633d8
    free(copy);
}
