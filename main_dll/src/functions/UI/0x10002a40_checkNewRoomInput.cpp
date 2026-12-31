#include <stdlib.h>
#include <wchar.h>
#include "UI.h"

// 0x10002a40 -- takes name and password from the dialog for a new chat room. When one is missing it says so and returns false. An open room has
// no password
bool __cdecl checkNewRoomInput()
{
    wcsncpy(enteredRoomName, roomNameField->text, 0x2d);   // 0x1005e080, 0x1005e118
    enteredRoomName[0x2c] = 0;   // 0x1005e080
    clearIfOnlySpaces(enteredRoomName);   // 0x1005e080
    if (wcslen(enteredRoomName) == 0) {   // 0x1005e080
        showConfirmationDialog(screenSurface, eqText.strings[SISATEXT_NO_ROOM_NAME], eqText.strings[SISATEXT_OKBUTTON], 0);   // 0x1005e1b0, 0x1007ff60
        return false;
    }
    if (roomPasswordField != 0) {   // 0x1005e128
        wcscpy(roomPassword, roomPasswordField->text);   // 0x10061aa4, 0x1005e128
        if (wcslen(roomPassword) == 0) {   // 0x10061aa4
            showConfirmationDialog(screenSurface, eqText.strings[SISATEXT_NO_PASSWORD], eqText.strings[SISATEXT_OKBUTTON], 0);   // 0x1005e1b0, 0x1007ff60
            return false;
        }
    }
    else
        wcscpy(roomPassword, emptyWideText);   // 0x10061aa4, 0x1005e12c
    return true;
}
