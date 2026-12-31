#include "Chat.h"

// 0x1001ab70 -- writes a line with date and time to journal.txt and shows it in the chat; spaces take the place of the color codes, in the caller's
// text too. Mistake of the DLL: a server's text of about 0x1d0 characters or more runs over line
void __cdecl writeJournalLine(wchar_t *text)
{
    time_t when;
    wchar_t date[0x80];
    wchar_t line[0x1fc];
    wchar_t *mark;

    if (journalFile == 0) {   // 0x100633dc
        journalFile = fopen("journal.txt", "a+");   // 0x100633dc
        if (journalFile == 0) {   // 0x100633dc
            SisaChatText((wchar_t *)eqText.strings[ERROR_CANT_OPEN_FILE_JOURNAL], getConfigFileReader(true, "eqfecfg.cfg")->language,   // 0x1007ff60
                CHATTEXT_SYSTEM);
            return;
        }
        mark = wcschr(text, L'<');
        while (mark != 0 && wcslen(mark) > 3 && mark[2] == L'>') {
            mark[0] = L' ';
            mark[1] = L' ';
            mark[2] = L' ';
            mark = wcschr(mark, L'<');
        }
        when = time(0);
        wcsftime(date, 0x80, eqText.strings[TIME_STAMP], localtime(&when));   // 0x1007ff60
        fwprintf(journalFile, L"%s %s\n", date, text);   // 0x100633dc
        swprintf(line, eqText.strings[JOURNAL_UPDATE], date, text);   // 0x1007ff60
        SisaChatText(line, getConfigFileReader(true, "eqfecfg.cfg")->language, CHATTEXT_NOTE);
        fclose(journalFile);   // 0x100633dc
        journalFile = 0;   // 0x100633dc
    } else {
        SisaChatText((wchar_t *)eqText.strings[ERROR_OPEN_FILE_JOURNAL], getConfigFileReader(true, "eqfecfg.cfg")->language, CHATTEXT_SYSTEM);   // 0x1007ff60
    }
}
