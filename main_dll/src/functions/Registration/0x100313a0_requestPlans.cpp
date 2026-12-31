#include "Registration.h"

// 0x100313a0 -- asks the server for the plans; its answer is SISAMSG_REGISTER
void __cdecl requestPlans()
{
    sendNetworkCommand(SISAMSG_REQUEST_REGISTER);
}
