#include "Chat.h"

// 0x1001ba80 -- "#version" shows the versions of the DLL and of its messages in the chat
void __cdecl processVersionCommand(const wchar_t *text)
{
    wchar_t line[0x28];

    if (wcsnicmp(L"#version", text, 8) == 0) {
        swprintf(line, eqText.strings[CLIENT_VERSION], IncommingConvert(getVersionString()));   // 0x1007ff60
        SisaChatText(line, getConfigFileReader(true, "eqfecfg.cfg")->language, CHATTEXT_SYSTEM);
        swprintf(line, eqText.strings[NETWORK_VERSION], L"12-4-2002 1800");   // 0x1007ff60
        SisaChatText(line, getConfigFileReader(true, "eqfecfg.cfg")->language, CHATTEXT_SYSTEM);
    }
}
