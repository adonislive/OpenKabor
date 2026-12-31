#include "DllMain.h"
#include <string.h>
#include <wchar.h>

// 0x100252b0 -- puts "none" in place of a server's address that doesn't begin with "eqworld-"
void __cdecl clearBadServerAddress(wchar_t *address)
{
    if (wcsnicmp(L"eqworld-", address, 8) != 0)
        wcscpy(address, L"none");
}
