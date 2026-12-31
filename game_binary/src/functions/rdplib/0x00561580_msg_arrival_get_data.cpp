#include "EQPlayer.h"
#include "EQ_PC.h"

#include "rdplib.h"   // rdplib declarations (real names, one header)


// 0x00561580 msg_arrival_get_data
#pragma optimize("t", on)
// 0x00561580
char* __cdecl msg_arrival_get_data(const msg_arrival_t* message_ptr) {
    const msg_arrival_t* m = message_ptr;
    int size = m->size;
    if (size) {
        return (char*)(m + 1);   // the data follows the header
    }
    return 0;
}
#pragma optimize("", on)
