#include "Comms.h"

// 0x1002cb40 -- sends the message that was put together since pack_begin
void __cdecl sendPackedMessage()
{
    connection_send(sisa_server, pack_data, pack_offset, 1, 1);   // 0x1028ccbc, 0x1028cde0, 0x10292de4
}
