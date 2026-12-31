#include <string.h>
#include "Comms.h"

// 0x1002d0b0 -- sends the new PIN, encrypted
void __cdecl sendNewPINToServer(const wchar_t *pin)
{
    char plain[24];
    char encrypted[24];

    strncpy(plain, OutgoingConvert(pin), sizeof(plain));
    encryptData(plain, encrypted, sizeof(encrypted));
    pack_begin(SISAMSG_CHANGE_PIN);
    pack_bytes(encrypted, sizeof(encrypted));
    connection_send(sisa_server, pack_data, pack_offset, 1, 1);   // 0x1028ccbc, 0x1028cde0, 0x10292de4
}
