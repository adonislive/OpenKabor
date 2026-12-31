#include "Chat.h"

// 0x1001b9e0 -- answers the last private message: "#reply" at the start of a line becomes "/" and that person's name. When there was no such message
// the line is emptied, and the chat says so. Mistake of the DLL: in a line that is nearly full, a name of 7 characters or more makes the text longer
// than the 0xfe characters of the input field and of typedLines
void __cdecl processReplyCommand(wchar_t *text)
{
    if (wcsnicmp(L"#reply", text, 6) == 0) {
        if (replyNameCount > 0) {   // 0x100633d4
            wcsncpy(replyLine, text, 0xfe);   // 0x10063038
            replyLine[0xfd] = 0;   // 0x10063038
            wcscpy(text, L"/");
            wcscat(text, getLastReplyName());
            wcscat(text, replyLine + 6);   // 0x10063038
        } else {
            wcscpy(text, emptyWideText);   // 0x1005e12c
            SisaChatText((wchar_t *)eqText.strings[NO_REPLY], getConfigFileReader(true, "eqfecfg.cfg")->language, CHATTEXT_SYSTEM);   // 0x1007ff60
        }
    }
}
