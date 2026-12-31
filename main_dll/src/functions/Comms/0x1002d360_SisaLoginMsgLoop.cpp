#include <stdio.h>
#include <wchar.h>
#include "Comms.h"

// 0x1002d360 SisaLoginMsgLoop (the Mac client's name) -- takes one message of the login server, waits up to 10 milliseconds for it and keeps what it
// brings; a text for the player goes to sisaScratchBuffer. Returns the message's number (SISAMSG_ERROR for SISAMSG_LOGIN_CANCELED, and when
// beginRegistration fails), 0 when there was none, SISA_CONNECTION_LOST when the connection is gone. Mistake of the DLL: it copies the server's texts
// without looking at their length: sisa_station_id has 0x22 characters, sisa_eqpassword 0x12 and accountStateText 0x200
int __cdecl SisaLoginMsgLoop()
{
    int messageNumber = 0;
    msg_arrival_t *message = receiveMessage(sisa_rdp, 10);   // 0x1022c948
    if (message != 0) {
        connection_t *sender = msg_arrival_get_sender(message);
        if (sender != 0) {
            if (connection_connected(sender) == 0) {
                fast_free(message);
                swprintf(sisaScratchBuffer, eqText.strings[SISATEXT_CONNECT_FAILED]);   // 0x101eb590, 0x1007ff60
                return SISA_CONNECTION_LOST;
            }
            char *data = msg_arrival_get_data(message);
            if (data == 0) {
                fast_free(message);
                swprintf(sisaScratchBuffer, eqText.strings[SISATEXT_CONNECT_FAILED]);   // 0x101eb590, 0x1007ff60
                return SISA_CONNECTION_LOST;
            }
            messageNumber = *(unsigned short *)data;
            switch (messageNumber) {
            case SISAMSG_LOGIN_TEXT:
                unpack_begin(data);
                wcscpy(sisaScratchBuffer, IncommingConvert(unpack_string()));   // 0x101eb590
                successful_login = true;   // 0x1028cd79
                break;
            case SISAMSG_ERROR:
                unpack_begin(data);
                wcscpy(sisaScratchBuffer, IncommingConvert(unpack_string()));   // 0x101eb590
                wcscpy(sisa_current_handle, emptyWideText);   // 0x1022b714, 0x1005e12c
                successful_login = false;   // 0x1028cd79
                break;
            case SISAMSG_CHANGE_PASSWORD:
                unpack_begin(data);
                wcscpy(sisaScratchBuffer, IncommingConvert(unpack_string()));   // 0x101eb590
                successful_login = false;   // 0x1028cd79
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
            case SISAMSG_LOGIN_OEM:
                unpack_begin(data);
                wcscpy(sisa_account_key, emptyWideText);   // 0x1022b590, 0x1005e12c
                wcscpy(sisa_station_id, IncommingConvert(unpack_string()));   // 0x1007fb28
                wcscpy(sisa_eqpassword, IncommingConvert(unpack_string()));   // 0x1022b73c
                lastServer = unpack_long();   // 0x1028cd90
                provider = unpack_long();   // 0x101eb1d8
                wcscpy(sisaScratchBuffer, IncommingConvert(unpack_string()));   // 0x101eb590
                sisa_logged_into_server = true;   // 0x1028ccc0
                successful_login = true;   // 0x1028cd79
                break;
            case SISAMSG_LOGIN_ACCEPTED:
            case SISAMSG_TRANSFER:
                unpack_begin(data);
                wcscpy(sisa_account_key, emptyWideText);   // 0x1022b590, 0x1005e12c
                wcscpy(sisa_station_id, IncommingConvert(unpack_string()));   // 0x1007fb28
                wcscpy(sisa_eqpassword, IncommingConvert(unpack_string()));   // 0x1022b73c
                lastServer = unpack_long();   // 0x1028cd90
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
            case SISAMSG_REPORT_REGISTER:
                unpack_begin(data);
                unpack_bytes(&accountRegistration, sizeof(accountRegistration));   // 0x10292e18
                break;
            case SISAMSG_LOGIN_CANCELED:
                wcscpy(sisaScratchBuffer, eqText.strings[SISATEXT_LOGIN_CANCELED]);   // 0x101eb590, 0x1007ff60
                messageNumber = SISAMSG_ERROR;
                successful_login = false;   // 0x1028cd79
                break;
            case SISAMSG_LOGIN_EXPIRED:
                wcscpy(sisaScratchBuffer, eqText.strings[SISATEXT_LOGIN_EXPIRED]);   // 0x101eb590, 0x1007ff60
                sisa_logged_into_server = true;   // 0x1028ccc0
                break;
            case SISAMSG_NEXT_CODE_ANSWER:
            case SISAMSG_NEXT_CODE_ANSWER2:
            case SISAMSG_PIN_ANSWER:
            case SISAMSG_PIN_ANSWER2:
            case SISAMSG_LOGIN_EXPIRED_TEXT:
                unpack_begin(data);
                wcscpy(sisaScratchBuffer, IncommingConvert(unpack_string()));   // 0x101eb590
                break;
            case SISAMSG_POLL:
                showPollDialog(data);
                break;
            case SISAMSG_REQUEST_PREMIUM_INFO: {
                unpack_begin(data);
                bool checkStatus = unpack_long() != 0;
                int kind = unpack_long();
                bool listed = unpack_long() != 0;
                int daysLeft = unpack_long();
                premiumInfo.checkStatus = checkStatus;   // 0x10294168
                if (!listed) {
                    premiumInfo.status = PREMIUMSTATUS_NOT_LISTED;   // 0x10294168
                } else {
                    switch (kind) {
                    case 1:
                        premiumInfo.status = PREMIUMSTATUS_INVITED;   // 0x10294168
                        break;
                    case 3:
                        premiumInfo.status = PREMIUMSTATUS_UNFINISHED;   // 0x10294168
                        break;
                    case 4:
                        premiumInfo.status = PREMIUMSTATUS_IN_LINE;   // 0x10294168
                        break;
                    case 5:
                        premiumInfo.status = PREMIUMSTATUS_ALLOWED;   // 0x10294168
                        break;
                    default:
                        premiumInfo.status = PREMIUMSTATUS_START_OVER;   // 0x10294168
                        break;
                    }
                }
                premiumInfo.daysLeft = daysLeft;   // 0x10294168
                premiumInfo.received = true;   // 0x10294168
                break;
            }
            }
        }
        fast_free(message);
    }
    return messageNumber;
}
