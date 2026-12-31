#include "CEverQuest.h"
#include "EQMisc.h"   // g_ScreenMode
extern "C" unsigned char g_0x00798614[];   // container of the data around 0x00798614
extern int g_0x00807df8; // MouseWheelSupport (Mac's data symbol _MouseWheelSupport, by use): initializeDirectInputMouse 0x0055b60c sets it when the mouse has a third axis
extern int g_0x008092e8; // mouse_client_x_dinput_accum (Zeal's name, EQMisc.h:620)
extern int g_0x008092ec; // mouse_client_y_dinput_accum (Zeal's name, EQMisc.h:621)
// 0x0055b3b9 GetMouseInputData
// a switch statement for the case dispatch

extern "C" unsigned char g_0x008092d8;
#include "dinput.h"   // IDirectInput8A / IDirectInputDevice8A, DIDEVCAPS, DIPROPDWORD, DIDEVICEOBJECTDATA (DirectX 8 SDK header)
extern "C" IDirectInputDevice8A* g_0x008092e4;
extern "C" DIMOUSESTATE g_0x008090a8;   // g_DI8MouseState
extern "C" int g_0x008092f0;
extern "C" int g_0x008092f4;
extern "C" int g_0x008092f8;

void __cdecl HandleMouseWheel(int);   // 0x0055b2e0

unsigned int __cdecl GetMouseInputData()   // 0x0055b3b9
{
    int zero = 0;
    bool needMouseStateUpdate;
    DWORD mouseDataSize;
    DIDEVICEOBJECTDATA mouseDataBuffer[128];

    IDirectInputDevice8A* dev;
    int result;

    mouseDataSize = 0x80;
    g_0x008092f0 = zero;
    g_0x008092f4 = zero;
    g_0x008092f8 = zero;
    needMouseStateUpdate = true;

    dev = g_DI8Mouse;   // 0x008092e4
    result = dev->GetDeviceData(sizeof(DIDEVICEOBJECTDATA), mouseDataBuffer, &mouseDataSize, 0);
    if (FAILED(result)) {
        dev = g_DI8Mouse;   // 0x008092e4
        result = dev->Acquire();
        if (FAILED(result)) return 7;
        dev = g_DI8Mouse;   // 0x008092e4
        result = dev->GetDeviceData(sizeof(DIDEVICEOBJECTDATA), mouseDataBuffer, &mouseDataSize, 0);
        if (FAILED(result)) return 7;
    }

    DWORD i = 0;
    if (mouseDataSize > (DWORD)zero) {
        BYTE* p = (BYTE*)&mouseDataBuffer[0].dwData;
        do {
            int ofs = *(int*)(p - 4);
            switch (ofs) {
            case DIMOFS_X:
                g_0x008092f0 += *(int*)p;
                break;
            case DIMOFS_Y:
                g_0x008092f4 += *(int*)p;
                break;
            case DIMOFS_Z:
                if (g_0x00807df8 != zero) {
                    if (g_pEverQuest->GameState == 5) {
                        HandleMouseWheel(*(int*)p);   // 0x0055b2e0
                    }
                }
                break;
            case DIMOFS_BUTTON0:
                needMouseStateUpdate = false;
                is_left_mouse_down_from_dinput = (unsigned char)zero;   // 0x00798617
                if ((*p & 0x80) != 0) is_left_mouse_down_from_dinput = 1;   // 0x00798617
                break;
            case DIMOFS_BUTTON1:
                needMouseStateUpdate = false;
                is_right_mouse_down_from_dinput = (unsigned char)zero;   // 0x00798616
                if ((*p & 0x80) != 0) is_right_mouse_down_from_dinput = 1;   // 0x00798616
                break;
            }
            i++;
            p += sizeof(DIDEVICEOBJECTDATA);
        } while (i < mouseDataSize);
    }

    int x_mov = g_0x008092f0;
    int y_mov = g_0x008092f4;
    if (x_mov != zero || y_mov != zero) {
        int sens = g_MousePointerSpeedMod;
        if (sens > 1) {
            int xa = sens * y_mov;
            int ya = sens * x_mov;
            mouse_client_x_dinput_accum += ya;   // 0x008092e8
            mouse_client_y_dinput_accum += xa;   // 0x008092ec
        } else {
            mouse_client_x_dinput_accum += x_mov;   // 0x008092e8
            mouse_client_y_dinput_accum += y_mov;   // 0x008092ec
        }

        if (mouse_client_x_dinput_accum < zero) mouse_client_x_dinput_accum = zero;   // 0x008092e8
        if (mouse_client_y_dinput_accum < zero) mouse_client_y_dinput_accum = zero;   // 0x008092ec

        int yMax;
        if (g_ScreenMode == 2 || g_bNewUI != (unsigned char)zero) {
            int xMax = g_mouse_screen_res_x - 1;
            if (mouse_client_x_dinput_accum > xMax) mouse_client_x_dinput_accum = xMax;   // 0x008092e8
            yMax = g_mouse_screen_res_y - 1;
        } else {
            if (mouse_client_x_dinput_accum > 0x274) mouse_client_x_dinput_accum = 0x274;   // 0x008092e8
            yMax = 0x1cb;
        }
        if (mouse_client_y_dinput_accum > yMax) mouse_client_y_dinput_accum = yMax;   // 0x008092ec
    }

    if (needMouseStateUpdate) {
        dev = g_DI8Mouse;   // 0x008092e4
        result = dev->GetDeviceState(sizeof(DIMOUSESTATE), &g_DI8MouseState);   // 0x008090a8
        if (result == DI_OK) {
            union { unsigned int dw; unsigned char b[4]; } btn;
            btn.dw = *(unsigned int*)g_DI8MouseState.rgbButtons;   // 0x008090b4
            is_left_mouse_down_from_dinput = btn.b[0] != 0;   // 0x00798617
            is_right_mouse_down_from_dinput = btn.b[1] != 0;   // 0x00798616
        }
    }

    return mouseDataSize;
}
