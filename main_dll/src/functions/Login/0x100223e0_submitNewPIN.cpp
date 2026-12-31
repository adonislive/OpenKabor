#include "Login.h"

// 0x100223e0 -- sends a new PIN when both texts are the same. Returns false when one is empty or they differ
bool __cdecl submitNewPIN(const wchar_t *pin, const wchar_t *again)
{
    if (wcslen(pin) == 0)
        return false;
    if (wcslen(again) == 0)
        return false;
    if (wcscmp(pin, again) != 0) {
        if (loginScreen == SCREEN_PIN_CHANGE)   // 0x10058650
            showStatusMessage(L"PINs must match");
        return false;
    }
    if (loginScreen == SCREEN_PIN_CHANGE)   // 0x10058650
        showStatusMessage(L"Updating to new PIN");
    sendNewPINToServer(pin);
    return true;
}
