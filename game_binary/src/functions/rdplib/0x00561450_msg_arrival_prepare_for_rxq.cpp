#include "EQPlayer.h"
#include "EQ_PC.h"

#include "rdplib.h"   // rdplib declarations (real names, one header)


// 0x00561450 msg_arrival_prepare_for_rxq
#pragma optimize("t", on)
// 0x00561450
void __cdecl msg_arrival_prepare_for_rxq(msg_arrival_t* messagePtr) {
    messagePtr->rxq_link.key = 0;
}
#pragma optimize("", on)
