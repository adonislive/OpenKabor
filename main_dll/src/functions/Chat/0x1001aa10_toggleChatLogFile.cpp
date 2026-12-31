#include "Chat.h"

// 0x1001aa10 -- begins to write the chat to chat.txt, or stops it, and says so in the chat
void __cdecl toggleChatLogFile()
{
    if (chatLogFile == 0) {   // 0x100633d8
        chatLogFile = fopen("chat.txt", "a+");   // 0x100633d8
        if (chatLogFile != 0)   // 0x100633d8
            SisaChatText((wchar_t *)eqText.strings[CHAT_LOG_ON], getConfigFileReader(true, "eqfecfg.cfg")->language, CHATTEXT_SYSTEM);   // 0x1007ff60
        else
            SisaChatText((wchar_t *)eqText.strings[ERROR_CANT_OPEN_FILE_LOG], getConfigFileReader(true, "eqfecfg.cfg")->language,   // 0x1007ff60
                CHATTEXT_SYSTEM);
    } else {
        fclose(chatLogFile);   // 0x100633d8
        chatLogFile = 0;   // 0x100633d8
        SisaChatText((wchar_t *)eqText.strings[CHAT_LOG_OFF], getConfigFileReader(true, "eqfecfg.cfg")->language, CHATTEXT_SYSTEM);   // 0x1007ff60
    }
}
