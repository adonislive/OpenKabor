#include "rdplib.h"

// 0x10039f10 msg_arrival_validate_fragment_arrival (the Mac client's name) -- checks a part against the first one of its message. Returns 0, or 2 when
// its total or its number doesn't fit. Mistake of the DLL: as long as the first one hasn't come nothing is checked, so a part whose number is above the
// total that the memory was taken for is written past the message's end
unsigned int __cdecl msg_arrival_validate_fragment_arrival(msg_arrival_t* msg, rdp_header_t* packet_header)
{
    unsigned int validationResult;
    validationResult = 0;
    if (msg->sender != 0) {
        if (((short)msg->frag_total != (short)packet_header->frag_total) ||
            ((short)(msg->msgid + packet_header->frag_number) != (short)packet_header->msgid)) {
            validationResult = 2;
        }
    }
    return validationResult;
}
