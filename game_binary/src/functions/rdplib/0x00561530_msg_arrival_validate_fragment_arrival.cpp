
// 0x00561530 msg_arrival_validate_fragment_arrival

#include "rdplib.h"   // rdplib declarations (real names, one header)
#pragma optimize("t", on)

// 0x00561530
unsigned int __cdecl msg_arrival_validate_fragment_arrival(msg_arrival_t* fragmentNodeDataPtr, rdp_header_t* packetHeaderPtr) {

  unsigned int validationResult;
  msg_arrival_t* arrival = fragmentNodeDataPtr;
  rdp_header_t* header = packetHeaderPtr;

  

  validationResult = 0;

  if (arrival->sender != 0) {

    if (((short)arrival->frag_total != (short)header->frag_total) ||

       ((short)((short)arrival->msgid + (short)header->frag_number) !=

        (short)header->msgid)) {

      validationResult = 2;

    }

  }

  return validationResult;

}
