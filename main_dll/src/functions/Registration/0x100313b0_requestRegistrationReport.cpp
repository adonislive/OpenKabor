#include "Registration.h"

// 0x100313b0 -- asks the server for the account's registration; its answer is SISAMSG_REPORT_REGISTER
void __cdecl requestRegistrationReport()
{
    sendNetworkCommand(SISAMSG_REQUEST_REPORT_REGISTER);
}
