#include "Chat.h"
#include "ServerList.h"
#include "Screens.h"

// 0x1001bb30 -- goes from the login server to the chat server, unless we are there. Returns true when we are there; otherwise we are back at the login
// server, and next becomes the server list, or the start menu when that fails too
bool __cdecl enterChatServer(short *next)
{
    if (!onChatServer) {   // 0x100633e0
        showWaitScreen(eqText.strings[CONNECT_CHAT]);   // 0x1007ff60
        closeNetworkLibrary();
        SisaOpenCommsDomain(chatServerAddress);   // 0x101de20c
        if (!SisaTransparentLogin(sisa_current_handle, accountPassword, 0)) {   // 0x1022b714, 0x1022c96c
            closeNetworkLibrary();
            wcscpy(sisaScratchBuffer, eqText.strings[CHAT_CONGESTED]);   // 0x101eb590, 0x1007ff60
            showConfirmationDialog(screenSurface, sisaScratchBuffer, eqText.strings[SISATEXT_OKBUTTON], 0);   // 0x1005e1b0, 0x101eb590, 0x1007ff60
            onChatServer = false;   // 0x100633e0; it is false already, but the bytes need the store
            showWaitScreen(eqText.strings[RETURN_LOGIN]);   // 0x1007ff60
            *next = SCREEN_SERVER_SELECT;
            if (!attemptLoginWithCredentials(sisa_current_handle, accountPassword, 0))   // 0x1022b714, 0x1022c96c
                *next = SCREEN_START_MENU;
        } else {
            onChatServer = true;   // 0x100633e0
        }
    }
    return onChatServer;   // 0x100633e0
}
