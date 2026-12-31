#include <windows.h>
#include <stdio.h>
#include <wchar.h>
#include "ChatList.h"
#include "ConfigFile.h"
#include "LocalizedText.h"
#include "Comms.h"

// the same as sendNetworkCommand, but inline: the bytes need it
static inline void sendCommand(int command)
{
    connection_send(sisa_server, (const char *)&command, 2, 1, 1);   // 0x1028ccbc
}

// 0x1002e330 -- takes the messages that wait for the chat, up to the first that the screen has to know of, and returns its number, 0 when there is
// none, SISA_CONNECTION_LOST when the connection is gone. Sends tracert's answer when tracert is done. Mistakes of the DLL: it copies the server's
// texts without looking at their length: name has 128 characters, color 4, currentRoom, passwordRoomName and a person's name 0x40, passwordRoomCreator
// 0x14, passwordRoomText3 and sisa_eqpassword 0x12, eq_server_selected 0x80, roomToEnter 0x840 and voteText 0xbb8; with more than 100 rooms in a list
// it writes past the end of the flags of chatRooms; and when our room isn't in the list, its color is read from the place in front of colors
int __cdecl processChatNetworkMessages()
{
    int messageNumber = 0;
    int language;
    wchar_t name[128];
    wchar_t color[4];

    if (!sisa_rdp_alive && sisa_logged_into_server)   // 0x1028ccb8, 0x1028ccc0
        return SISA_CONNECTION_LOST;

    if (tracertHandle != 0) {   // 0x1028cd9c
        DWORD code = 0;
        GetExitCodeProcess(tracertHandle, &code);   // 0x1028cd9c
        if (code != STILL_ACTIVE)
            handleTracertCompletion(code, tracertServer, tracertFirstText);   // 0x1026cc38, 0x101eb1dc
    }

    msg_arrival_t *message = receiveMessage(sisa_rdp, 10);   // 0x1022c948
    while (message != 0) {
        connection_t *sender = msg_arrival_get_sender(message);
        if (sender != 0) {
            if (connection_connected(sender) == 0) {
                fast_free(message);
                return SISA_CONNECTION_LOST;
            }
            char *data = msg_arrival_get_data(message);
            if (data == 0) {
                fast_free(message);
                return SISA_CONNECTION_LOST;
            }
            messageNumber = *(unsigned short *)data;
            // the types of kind, order, flags and index differ from message to message: the bytes need them so
            switch (messageNumber) {
            case SISAMSG_VOTE:
                unpack_begin(data);
                voteAnswerCount = unpack_long();   // 0x101e6e24
                wcscpy(voteText, IncommingConvert(unpack_string()));   // 0x101e6e28
                break;
            case SISAMSG_POLL:
                showPollDialog(data);
                break;
            case SISAMSG_GUILD:
                processGuildForm(data);
                break;
            case SISAMSG_ASK_ROOM_PASSWORD:
                unpack_begin(data);
                wcscpy(passwordRoomName, IncommingConvert(unpack_string()));   // 0x1022b648
                wcscpy(passwordRoomCreator, IncommingConvert(unpack_string()));   // 0x1022b6c8
                wcscpy(passwordRoomText3, IncommingConvert(unpack_string()));   // 0x1022b6f0
                break;
            case SISAMSG_SYSTEM_INFO:
            case SISAMSG_SYSTEM_INFO2:
                collectAndSendSystemInfo(data, messageNumber);
                messageNumber = 0;
                break;
            case SISAMSG_TRACERT:
                executeTracertCommand(data);
                break;
            case SISAMSG_REQUEST_FILE:
                sendRequestedFile(data);
                messageNumber = 0;
                break;
            case SISAMSG_CHAT_WELCOME:
                unpack_begin(data);
                SisaChatText(IncommingConvert(unpack_string()), getConfigFileReader(true, "eqfecfg.cfg")->language, CHATTEXT_SYSTEM);
                messageNumber = 0;
                break;
            case SISAMSG_BANNER:
                banner_read(data);
                break;
            case SISAMSG_LIST_ROOMS:
            case SISAMSG_UPDATE_ROOMS: {
                chatRooms->clearChatData();   // 0x1028cd6c
                unpack_begin(data);
                int count = unpack_long();
                for (int i = 0; i < count; i++) {
                    unsigned short kind = unpack_byte();
                    int order = unpack_byte();
                    wcscpy(name, IncommingConvert(unpack_string()));
                    wcscpy(color, IncommingConvert(unpack_string()));
                    if (i == 0)
                        wcscpy(roomToEnter, name);   // 0x1022b7c4
                    chatRooms->addChatEntry(name, color, kind, 0, 0);   // 0x1028cd6c
                    chatRooms->setValue(CHATLIST_FLAGS, i, order);   // 0x1028cd6c
                }
                if (*(short *)data == SISAMSG_LIST_ROOMS) {   // messageNumber would do, but gives other bytes, here and below
                    pack_begin(SISAMSG_ENTER_ROOM);
                    pack_byte(1);
                    pack_string(OutgoingConvert(roomToEnter));   // 0x1022b7c4
                    connection_send(sisa_server, pack_data, pack_offset, 1, 1);   // 0x1028ccbc, 0x1028cde0, 0x10292de4
                    sendCommand(SISAMSG_BANNER);
                }
                break;
            }
            case SISAMSG_PERSON_RENAMED: {
                unpack_begin(data);
                wcscpy(name, IncommingConvert(unpack_string()));
                short index = chatPeople->findChatEntryIndex(name);   // 0x1028cd70
                if (index != -1)
                    wcscpy(chatPeople->names[index], IncommingConvert(unpack_string()));   // 0x1028cd70
                break;
            }
            case SISAMSG_ROOM_ENTERED:
                chatPeople->clearChatData();   // 0x1028cd70
                // fall through
            case SISAMSG_ENTER_ROOM: {
                unpack_begin(data);
                int count = unpack_long();
                if (*(short *)data == SISAMSG_ROOM_ENTERED) {
                    wcscpy(currentRoom, IncommingConvert(unpack_string()));   // 0x1022c8c8
                    wcscpy(roomToEnter, currentRoom);   // 0x1022b7c4, 0x1022c8c8
                    short index = chatRooms->findChatEntryIndex(currentRoom);   // 0x1028cd6c, 0x1022c8c8
                    chatRooms->selected = index;   // 0x1028cd6c
                    wcscpy(color, chatRooms->colors[index]);   // 0x1028cd6c
                    // name holds the line for the chat here: with a variable of its own the bytes differ
                    swprintf(name, eqText.strings[SISATEXT_ENTER_ROOM], color, currentRoom);   // 0x1007ff60, 0x1022c8c8
                    SisaChatText(name, getConfigFileReader(true, "eqfecfg.cfg")->language, CHATTEXT_SYSTEM);
                }
                chatPeople->changed = true;   // 0x1028cd70
                for (int i = 0; i < count; i++) {
                    unsigned short flags = unpack_byte();
                    int number = unpack_long();
                    wcscpy(name, IncommingConvert(unpack_string()));
                    short index = chatPeople->findChatEntryIndex(name);   // 0x1028cd70
                    if (index != -1)
                        chatPeople->updateChatEntry(index, name, 0, 0, flags, number);   // 0x1028cd70
                    else
                        chatPeople->addChatEntry(name, 0, 0, flags, number);   // 0x1028cd70
                }
                break;
            }
            case SISAMSG_LEAVE_ROOM: {
                unpack_begin(data);
                int count = unpack_long();
                chatPeople->changed = true;   // 0x1028cd70
                for (int i = 0; i < count; i++) {
                    wcscpy(name, IncommingConvert(unpack_string()));
                    int index = chatPeople->findChatEntryIndex(name);   // 0x1028cd70
                    if (index != -1)
                        chatPeople->removeChatEntry(index);   // 0x1028cd70
                }
                break;
            }
            case SISAMSG_ROOM_REMOVED: {
                unpack_begin(data);
                wcscpy(name, IncommingConvert(unpack_string()));
                int index = chatRooms->findChatEntryIndex(name);   // 0x1028cd6c
                if (index != -1)
                    chatRooms->removeChatEntry(index);   // 0x1028cd6c
                break;
            }
            case SISAMSG_ROOM_ADDED: {
                unpack_begin(data);
                unsigned short kind = unpack_byte();
                wcscpy(name, IncommingConvert(unpack_string()));
                if (chatRooms->findChatEntryIndex(name) == -1)   // 0x1028cd6c
                    chatRooms->addChatEntry(name, 0, kind, 0, 0);   // 0x1028cd6c
                break;
            }
            case SISAMSG_ROOM_CHANGED: {
                unpack_begin(data);
                unsigned short kind = unpack_byte();
                wcscpy(name, IncommingConvert(unpack_string()));
                int index = chatRooms->findChatEntryIndex(name);   // 0x1028cd6c
                if (index != -1)
                    chatRooms->updateChatEntry(index, name, 0, kind);   // 0x1028cd6c
                else
                    chatRooms->addChatEntry(name, 0, kind, 0, 0);   // 0x1028cd6c
                break;
            }
            case SISAMSG_CREATE_ROOM:
                unpack_begin(data);
                if (unpack_byte() != 0) {
                    wcscpy(roomToEnter, IncommingConvert(unpack_string()));   // 0x1022b7c4
                    pack_begin(SISAMSG_ENTER_ROOM);
                    pack_byte(0);
                    pack_string(OutgoingConvert(roomToEnter));   // 0x1022b7c4
                    connection_send(sisa_server, pack_data, pack_offset, 1, 1);   // 0x1028ccbc, 0x1028cde0, 0x10292de4
                } else {
                    showTextDialog(eqText.strings[SISATEXT_FAILED_CREATE_ROOM], 5);   // 0x1007ff60
                }
                break;
            case SISAMSG_ROOM_ORDER: {
                unpack_begin(data);
                unsigned short order = unpack_byte();
                wcscpy(name, IncommingConvert(unpack_string()));
                int index = chatRooms->findChatEntryIndex(name);   // 0x1028cd6c
                if (index != -1)
                    chatRooms->setValue(CHATLIST_FLAGS, index, order);   // 0x1028cd6c
                break;
            }
            case SISAMSG_CHAT:
                unpack_begin(data);
                language = unpack_byte();
                SisaChatText(IncommingConvert(unpack_string()), language, CHATTEXT_ROOM);
                messageNumber = 0;
                break;
            case SISAMSG_COMMAND_FAILED:
                SisaChatText((wchar_t *)eqText.strings[SISATEXT_CMD_FAILED], getConfigFileReader(true, "eqfecfg.cfg")->language,   // 0x1007ff60
                    CHATTEXT_SYSTEM);
                messageNumber = 0;
                break;
            case SISAMSG_LONG_SYSTEM_TEXT:
                unpack_begin(data);
                SisaChatText(IncommingConvert(unpack_compressed_string()), getConfigFileReader(true, "eqfecfg.cfg")->language, CHATTEXT_SYSTEM);
                messageNumber = 0;
                break;
            case SISAMSG_SYSTEM_TEXT:
                unpack_begin(data);
                SisaChatText(IncommingConvert(unpack_string()), getConfigFileReader(true, "eqfecfg.cfg")->language, CHATTEXT_SYSTEM);
                messageNumber = 0;
                break;
            case SISAMSG_PRIVATE_CHAT:
                unpack_begin(data);
                language = unpack_byte();
                SisaChatText(IncommingConvert(unpack_string()), language, CHATTEXT_PRIVATE);
                wcscpy(sisaScratchBuffer, IncommingConvert(unpack_string()));   // 0x101eb590
                break;
            case SISAMSG_PLAYER_ON_SERVER:
                unpack_begin(data);
                wcscpy(eq_server_selected, IncommingConvert(unpack_string()));   // 0x1007fc28
                break;
            case SISAMSG_PLAY_GAME:
                unpack_begin(data);
                wcscpy(sisaScratchBuffer, IncommingConvert(unpack_string()));   // 0x101eb590
                if (wcslen(sisaScratchBuffer) == 0)   // 0x101eb590
                    wcscpy(sisa_eqpassword, IncommingConvert(unpack_string()));   // 0x1022b73c
                break;
            case SISAMSG_LANGUAGE:
                unpack_begin(data);
                language = unpack_long();
                getConfigFileReader(true, "eqfecfg.cfg")->language = language;
                // reads it back: with language itself the bytes differ
                getConfigFileReader(true, "eqfecfg.cfg")->updateConfigValue("[LANGUAGE]", getConfigFileReader(true, "eqfecfg.cfg")->language);
                eqText.reloadTexts();   // 0x1007ff60
                break;
            case SISAMSG_OPEN_CREATE_ROOM:
            case SISAMSG_OPEN_CREATE_GUILD:
            case SISAMSG_JOURNAL:
            case SISAMSG_END_CHAT_TEXT:
            case SISAMSG_MACRO:
                unpack_begin(data);
                wcscpy(sisaScratchBuffer, IncommingConvert(unpack_string()));   // 0x101eb590
                break;
            }
        }
        fast_free(message);
        if (messageNumber != 0)
            return messageNumber;
        message = receiveMessage(sisa_rdp, 10);   // 0x1022c948
    }
    return 0;
}
