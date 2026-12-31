#include "Account.h"

// 0x10018580 -- opens a web page. Returns false when the program for it could not be started. Mistake of the DLL: the handles of the new process stay
// open
bool __cdecl launchBrowserWithURL(const wchar_t *address)
{
    PROCESS_INFORMATION process;
    STARTUPINFOA startup;
    wchar_t path[0x100];
    wchar_t command[0x200];

    getBrowserPath(path, 0x100);
    GetStartupInfoA(&startup);
    _snwprintf(command, 0x200, L"%s %S", path, OutgoingConvert(address));
    command[0x1ff] = 0;
    if (CreateProcessA(0, OutgoingConvert(command), 0, 0, 0, 0, 0, 0, &startup, &process))
        return true;
    return false;
}
