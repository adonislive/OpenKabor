
// 0x004f6439 /chat
// __cdecl, 2 params: unused (player ptr), char* messageText

#include <string.h>  // strcpy, strcat (the real C runtime header)



#include "StringTable.h"


#include "CEverQuest.h"

void __cdecl do_chat(EQPlayer* unused, char* messageText)   // 0x004f6439
{
    char formattedMessage[0x800];

    if (messageText != 0 && *messageText != 0) {
        if (*messageText != ';') {
            formattedMessage[0] = ';';
            formattedMessage[1] = 0;
            strcat(formattedMessage, messageText);  // 0x005c63d0
        } else {
            strcpy(formattedMessage, messageText);  // 0x005c63c0
        }
        g_pEverQuest->DoPercentConvert(formattedMessage, 1); // 0x00538110
        g_pEverQuest->ChatServerMessage(formattedMessage); // 0x00524de9
        return;
    }

    g_pEverQuest->dsp_chat( // 0x00537f99
        g_pStringTable->getString(STR_USAGE_CHAT_TEXT, 0), // 0x007f9490; 0x00550efe
        0x111,
        1
    );
}
