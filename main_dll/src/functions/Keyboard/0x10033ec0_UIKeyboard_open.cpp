#include <stdio.h>
#include "Keyboard.h"

// 0x10033ec0 -- starts reading the keyboard. The characters of the keys come from Keyboard.txt; when that file is missing it is written, from the
// DLL's own two tables. Returns 0, or 1 to 5 for the step that failed, or the error of the last step, Acquire
int UIKeyboard::open(HINSTANCE instance, HWND window)
{
    GUID keyboardGuid = GUID_SysKeyboard;     // without this copy the bytes differ

    FILE *file = fopen("Keyboard.txt", "rt");
    if (file == 0) {
        file = fopen("Keyboard.txt", "wt");
        if (file != 0) {
            fwrite(mKeymapArray, 256, 1, file);   // 0x10059a08
            fwrite(mKeymapShiftArray, 256, 1, file);   // 0x10059b08
            fclose(file);
        }
    } else {
        fread(mKeymapArray, 256, 1, file);   // 0x10059a08
        fread(mKeymapShiftArray, 256, 1, file);   // 0x10059b08
        if (!feof(file))
            fread(mKeymapAltArray, 256, 1, file);   // 0x10295ab8
        fclose(file);
    }

    if (directInput != 0) {   // 0x10295ab4
        directInput->AddRef();   // 0x10295ab4
    } else if (DirectInput8Create(instance, DIRECTINPUT_VERSION, IID_IDirectInput8W, (void **)&directInput, 0) != 0) {   // 0x10295ab4
        close();
        return 1;
    }
    if (directInput->CreateDevice(keyboardGuid, &device, 0) != 0) {   // 0x10295ab4
        close();
        return 2;
    }
    if (device->SetCooperativeLevel(window, DISCL_BACKGROUND | DISCL_NONEXCLUSIVE) != 0) {
        close();
        return 3;
    }
    if (device->SetDataFormat(&c_dfDIKeyboard) != 0) {
        close();
        return 4;
    }

    DIPROPDWORD bufferSize;
    bufferSize.diph.dwSize = sizeof(DIPROPDWORD);
    bufferSize.diph.dwHeaderSize = sizeof(DIPROPHEADER);
    bufferSize.diph.dwObj = 0;
    bufferSize.diph.dwHow = DIPH_DEVICE;
    bufferSize.dwData = 32;                   // the buffer holds 32 key events
    if (device->SetProperty(DIPROP_BUFFERSIZE, &bufferSize.diph) != 0) {
        close();
        return 5;
    }
    int error = device->Acquire();
    if (error != 0) {
        close();
        return error;
    }
    return 0;
}
