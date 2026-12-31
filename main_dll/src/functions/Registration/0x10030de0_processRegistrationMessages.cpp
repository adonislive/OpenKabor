#include <string.h>
#include <wchar.h>
#include "Account.h"

// The compiler copies a shared end into the branches of the first function of a file. In the original this function was not the first in its file, so
// an empty function stands in front of it here; the linker drops it.
__inline void notFirst() { }
extern void notFirst();

// 0x10030de0 -- takes the server's messages on the account screens: their texts go to sisaScratchBuffer, their values to the variables. Returns the
// number of the last message, 0 when there was none, SISA_CONNECTION_LOST when the connection is lost. Mistake of the DLL: a server's coupon number of
// 0x40 characters or more runs over accountBilling.coupon
int __cdecl processRegistrationMessages()
{
    int messageNumber = 0;
    msg_arrival_t *message = receiveMessage(sisa_rdp, 1);   // 0x1022c948
    while (message != 0) {
        connection_t *sender = msg_arrival_get_sender(message);
        if (sender == 0 || connection_connected(sender) == 0) {
            fast_free(message);
            return SISA_CONNECTION_LOST;
        }
        char *data = msg_arrival_get_data(message);
        if (data == 0) {
            fast_free(message);
            return SISA_CONNECTION_LOST;
        }
        messageNumber = *(unsigned short *)data;
        switch (messageNumber) {
        case SISAMSG_ERROR:
        case SISAMSG_REGISTRATION_REFUSED:
        case SISAMSG_BILLING_REFUSED:
        case SISAMSG_COUPON_REFUSED:
        case SISAMSG_END_BILLING:
            unpack_begin(data);
            wcscpy(sisaScratchBuffer, IncommingConvert(unpack_string()));   // 0x101eb590
            break;
        case SISAMSG_REGISTRATION_DONE:
            wcscpy(sisa_current_handle, IncommingConvert(accountRegistration.handle));   // 0x1022b714, 0x10292e18
            break;
        case SISAMSG_REGISTRATION_DONE_TEXT:
            unpack_begin(data);
            wcscpy(sisa_current_handle, IncommingConvert(accountRegistration.handle));   // 0x1022b714, 0x10292e18
            wcscpy(sisaScratchBuffer, IncommingConvert(unpack_string()));   // 0x101eb590
            wcscat(sisaScratchBuffer, IncommingConvert(unpack_string()));   // 0x101eb590
            break;
        case SISAMSG_COUPON_VALUE:
            unpack_begin(data);
            strcpy(accountBilling.coupon, unpack_string());   // 0x10293e98
            wcscpy(sisaScratchBuffer, IncommingConvert(unpack_string()));   // 0x101eb590
            break;
        case SISAMSG_HISTORY:
            processAccountHistory(data);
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
        case SISAMSG_PREMIUM_DISCOUNT:
            unpack_begin(data);
            wcsncpy(sisaScratchBuffer, IncommingConvert(unpack_string()), 0x20000);   // 0x101eb590
            sisaScratchBuffer[0x1ffff] = 0;   // 0x101eb590
            break;
        }
        fast_free(message);
        message = receiveMessage(sisa_rdp, 1);   // 0x1022c948
    }
    return messageNumber;
}
