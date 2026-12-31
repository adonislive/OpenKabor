#include "Registration.h"

// 0x10031370 -- asks for the account history: count lines, beginning with line first
void __cdecl requestAccountHistory(int first, int count)
{
    pack_begin(SISAMSG_REQUEST_HISTORY);
    pack_long(first);
    pack_long(count);
    sendPackedMessage();
}
