#include "Chat.h"

// 0x1001a9a0 -- begins to write the chat to chat.txt and says so in the chat; does nothing when it is written already
void __cdecl openChatLogFile()
{
    if (chatLogFile == 0) {   // 0x100633d8
        chatLogFile = fopen("chat.txt", "a+");   // 0x100633d8
        if (chatLogFile != 0)   // 0x100633d8
            SisaChatText((wchar_t *)eqText.strings[CHAT_LOG_ON], getConfigFileReader(true, "eqfecfg.cfg")->language, CHATTEXT_SYSTEM);   // 0x1007ff60
        else
            SisaChatText((wchar_t *)eqText.strings[ERROR_CANT_OPEN_FILE_LOG], getConfigFileReader(true, "eqfecfg.cfg")->language,   // 0x1007ff60
                CHATTEXT_SYSTEM);
    }
}
