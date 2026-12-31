#include "Chat.h"
#include "Screens.h"

// 0x1001bbf0 -- goes back from the chat server to the login server; next becomes the start menu when that fails
void __cdecl leaveChatServer(short *next)
{
    if (onChatServer) {   // 0x100633e0
        showWaitScreen(eqText.strings[CONNECT_LOGIN]);   // 0x1007ff60
        closeNetworkLibrary();
        if (!attemptLoginWithCredentials(sisa_current_handle, accountPassword, 0))   // 0x1022b714, 0x1022c96c
            *next = SCREEN_START_MENU;
    }
    onChatServer = false;   // 0x100633e0
}
