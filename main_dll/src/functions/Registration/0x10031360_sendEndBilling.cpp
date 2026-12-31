#include "Registration.h"

// 0x10031360 -- tells the server to end the account's billing
void __cdecl sendEndBilling()
{
    sendNetworkCommand(SISAMSG_END_BILLING);
}
