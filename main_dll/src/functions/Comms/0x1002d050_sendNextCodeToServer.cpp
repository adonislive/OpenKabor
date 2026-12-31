#include <string.h>
#include "Comms.h"

// 0x1002d050 -- sends the next code, encrypted
void __cdecl sendNextCodeToServer(const wchar_t *code)
{
    char plain[24];
    char encrypted[24];

    strncpy(plain, OutgoingConvert(code), sizeof(plain));
    encryptData(plain, encrypted, sizeof(encrypted));
    pack_begin(SISAMSG_NEXT_CODE);
    pack_bytes(encrypted, sizeof(encrypted));
    connection_send(sisa_server, pack_data, pack_offset, 1, 1);   // 0x1028ccbc, 0x1028cde0, 0x10292de4
}
