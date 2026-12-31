#include "DllMain.h"

// 0x10024070 -- always returns true. initializeGameResources 0x10024080 asks it at its end; what it was meant to check isn't known
bool __cdecl alwaysTrue()
{
    return true;
}
