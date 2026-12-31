#include "Comms.h"

// 0x1002eef0 -- asks the server for a new password
void __cdecl sendPasswordChangeToServer(const wchar_t *oldPassword, const wchar_t *newPassword)
{
    pack_begin(SISAMSG_CHANGE_PASSWORD);
    pack_string(OutgoingConvert(oldPassword));
    pack_string(OutgoingConvert(newPassword));
    connection_send(sisa_server, pack_data, pack_offset, 1, 1);   // 0x1028ccbc, 0x1028cde0, 0x10292de4
}
