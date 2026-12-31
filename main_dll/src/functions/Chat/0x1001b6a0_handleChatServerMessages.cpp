#include "Chat.h"

// 0x1001b6a0 -- takes the chat's messages and does what they ask for around the chat: the lists, dialogs, files. Returns the message's number, cut to
// 2 bytes; a lost connection acts like the Escape key
short __cdecl handleChatServerMessages()
{
    int messageNumber;

    messageNumber = processChatNetworkMessages();
    switch (messageNumber) {
    case SISAMSG_ROOM_ADDED:
    case SISAMSG_ROOM_REMOVED:
    case SISAMSG_ROOM_CHANGED:
    case SISAMSG_UPDATE_ROOMS:
        updateRoomList();
        break;
    case SISAMSG_ASK_ROOM_PASSWORD:
        showRoomPasswordDialog();
        if (wcslen(roomPassword) != 0)   // 0x10061aa4
            sendRoomPassword(roomPassword);   // 0x10061aa4
        updateRoomList();
        break;
    case SISAMSG_PRIVATE_CHAT:
        addReplyName(sisaScratchBuffer);   // 0x101eb590
        break;
    case SISAMSG_CREATE_ROOM:
    case SISAMSG_ROOM_ENTERED:
    case SISAMSG_DRAW_ROOMS:
        scrollToCurrentRoom = true;   // 0x10057fca
        updateRoomList();
        // fall through
    case SISAMSG_ENTER_ROOM:
    case SISAMSG_LEAVE_ROOM:
    case SISAMSG_DRAW_PEOPLE:
    case SISAMSG_PERSON_RENAMED:
    case SISAMSG_ROOM_ORDER:
        updatePeopleList();
        break;
    case SISAMSG_OPEN_CREATE_ROOM:
        showNewRoomDialog(screenSurface, sisaScratchBuffer, false);   // 0x1005e1b0, 0x101eb590
        break;
    case SISAMSG_TRACERT:
        SisaChatText((wchar_t *)eqText.strings[TRACERT_WARNING], getConfigFileReader(true, "eqfecfg.cfg")->language, CHATTEXT_SYSTEM);   // 0x1007ff60
        break;
    case SISAMSG_OPEN_CREATE_GUILD:
        showNewRoomDialog(screenSurface, sisaScratchBuffer, true);   // 0x1005e1b0, 0x101eb590
        break;
    case SISAMSG_TOGGLE_CHAT_LOG:
        toggleChatLogFile();
        break;
    case SISAMSG_JOURNAL:
        writeJournalLine(sisaScratchBuffer);   // 0x101eb590
        break;
    case SISAMSG_OPEN_CHAT_LOG:
        openChatLogFile();
        break;
    case SISAMSG_TIME_STAMP:
        showTimeInChat();
        break;
    case SISA_CONNECTION_LOST:
        event_post(UIEVENT_KEY, (void *)UIKEY_ESCAPE, 0, 0);
        break;
    }
    return messageNumber;
}
