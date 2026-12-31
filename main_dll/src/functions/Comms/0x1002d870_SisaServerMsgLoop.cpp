#include <stdio.h>
#include <string.h>
#include <time.h>
#include <wchar.h>
#include "DllMain.h"
#include "Comms.h"

// 0x1002d870 SisaServerMsgLoop (the Mac client's name) -- takes one message as SisaLoginMsgLoop does, for the screens after the login: servers, guilds,
// expansions, news. But it returns SISAMSG_ERROR when the connection is gone. Mistakes of the DLL: when the server says to wait before playing, its
// text should come again until the time is over, but pcDelay gets the present time without the wait, so that never happens; and it copies the server's
// texts without looking at their length, those of SisaLoginMsgLoop and also voteText (0xbb8 characters) and eq_server_selected (0x80), and pageEntries (10
// entries a page, 200 characters each) gets as many and as long ones as the server says
int __cdecl SisaServerMsgLoop()
{
    int messageNumber = 0;
    time_t now = 0;
    msg_arrival_t *message = receiveMessage(sisa_rdp, 10);   // 0x1022c948
    if (message != 0) {
        connection_t *sender = msg_arrival_get_sender(message);
        if (sender != 0) {
            if (connection_connected(sender) == 0) {
                fast_free(message);
                swprintf(sisaScratchBuffer, eqText.strings[SISATEXT_CONNECT_FAILED]);   // 0x101eb590, 0x1007ff60
                return SISAMSG_ERROR;
            }
            char *data = msg_arrival_get_data(message);
            if (data == 0) {
                fast_free(message);
                swprintf(sisaScratchBuffer, eqText.strings[SISATEXT_CONNECT_FAILED]);   // 0x101eb590, 0x1007ff60
                return SISAMSG_ERROR;
            }
            messageNumber = *(unsigned short *)data;
            switch (messageNumber) {
            case SISAMSG_PAGES: {
                unpack_begin(data);
                for (int page = 0; page < 5; page++) {
                    pageEntryCounts[page] = unpack_long();   // 0x1028cd7c
                    for (int i = 0; i < pageEntryCounts[page]; i++) {   // 0x1028cd7c
                        pageEntries[page][i].field_00 = unpack_long();   // 0x101e8938
                        pageEntries[page][i].field_04 = unpack_long();   // 0x101e8938
                        strcpy(pageEntries[page][i].text, unpack_string());   // 0x101e8938
                    }
                }
                break;
            }
            case SISAMSG_VOTE:
                unpack_begin(data);
                voteAnswerCount = unpack_long();   // 0x101e6e24
                wcscpy(voteText, IncommingConvert(unpack_string()));   // 0x101e6e28
                break;
            case SISAMSG_POLL:
                if (!pollShown) {   // 0x1028cda0
                    showPollDialog(data);
                    pollShown = true;   // 0x1028cda0
                    messageNumber = SISAMSG_LIST_EQSERVERS;   // as if the list of servers had come
                }
                break;
            case SISAMSG_GUILD:
                processGuildForm(data);
                break;
            case SISAMSG_LIST_GUILDS:
                processGuildList(data);
                break;
            case SISAMSG_ERROR:
            case SISAMSG_TRANSFER_ANSWER:
            case SISAMSG_TRANSFER_ANSWER2:
                unpack_begin(data);
                wcscpy(sisaScratchBuffer, IncommingConvert(unpack_string()));   // 0x101eb590
                break;
            case SISAMSG_PLAY_GAME:
                unpack_begin(data);
                wcscpy(sisaScratchBuffer, IncommingConvert(unpack_string()));   // 0x101eb590
                if (wcslen(sisaScratchBuffer) != 0) {   // 0x101eb590
                    messageNumber = SISAMSG_ERROR;
                    delay = unpack_long();   // 0x1028cd68
                    if (delay != 0)   // 0x1028cd68
                        pcDelay.Insert(sisaScratchBuffer, time(&now));   // 0x101805a0, 0x101eb590
                } else {
                    wcscpy(sisa_eqpassword, IncommingConvert(unpack_string()));   // 0x1022b73c
                    delay = 0;   // 0x1028cd68
                }
                break;
            case SISAMSG_BANNER:
                banner_read(data);
                break;
            case SISAMSG_PLAYER_ON_SERVER:
                unpack_begin(data);
                wcscpy(eq_server_selected, IncommingConvert(unpack_string()));   // 0x1007fc28
                break;
            case SISAMSG_LIST_EQSERVERS:
                processGameServerList(data);
                break;
            case SISAMSG_LIST_TRANSFER_SERVERS:
                processTransferServerList(data);
                break;
            case SISAMSG_OPTION_LOGIN:
                unpack_begin(data);
                wcscpy(sisa_station_id, IncommingConvert(unpack_string()));   // 0x1007fb28
                wcscpy(sisa_eqpassword, IncommingConvert(unpack_string()));   // 0x1022b73c
                accountState = unpack_long();   // 0x1005e294
                wcscpy(accountStateText, IncommingConvert(unpack_string()));   // 0x1005e2bc
                sisa_logged_into_server = true;   // 0x1028ccc0
                successful_login = true;   // 0x1028cd79
                break;
            case SISAMSG_REGISTER:
                sisa_logged_into_server = true;   // 0x1028ccc0
                unpack_begin(data);
                if (!beginRegistration()) {
                    wcscpy(sisaScratchBuffer, eqText.strings[SISATEXT_REGISTER_DLOAD_FAILED]);   // 0x101eb590, 0x1007ff60
                    return SISAMSG_ERROR;
                }
                break;
            }
        } else if (pcDelay.filled && pcDelay.stamp > time(&now)) {   // 0x101805a0
            wcscpy(sisaScratchBuffer, pcDelay.Get());   // 0x101eb590, 0x101805a0
            return SISAMSG_ERROR;
        }
        fast_free(message);
    }
    return messageNumber;
}
