#include "Login.h"

// 0x10022460 -- sends the next code. Returns false when it is empty
bool __cdecl submitNextCode(const wchar_t *code)
{
    if (wcslen(code) == 0)
        return false;
    if (loginScreen == SCREEN_NEXT_CODE)   // 0x10058650
        showStatusMessage(L"Checking Next Code");
    sendNextCodeToServer(code);
    return true;
}
