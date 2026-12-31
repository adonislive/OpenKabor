#include "ServerList.h"

// 0x100275b0 -- the screen that the button REGISTER EXPANSION leads to. The argument flags, the account's expansions, isn't used
int __cdecl getExpansionScreen(int flags)
{
    return SCREEN_EXPANSION_KEY;
}
