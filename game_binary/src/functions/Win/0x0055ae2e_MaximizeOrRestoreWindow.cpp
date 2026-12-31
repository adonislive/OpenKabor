
// 0x0055ae2e MaximizeOrRestoreWindow

typedef void* HWND;
typedef unsigned int UINT;
typedef unsigned int WPARAM;
typedef long LPARAM;
typedef long LRESULT;

extern "C" __declspec(dllimport) LRESULT __stdcall SendMessageA(HWND, UINT, WPARAM, LPARAM);

extern "C" HWND g_0x00807e04;

extern "C" void MaximizeOrRestoreWindow(char maximize)   // 0x0055ae2e
{
    if (maximize) {
        SendMessageA(g_0x00807e04, 0x112, 0xf030, 0);
    } else {
        SendMessageA(g_0x00807e04, 0x112, 0xf120, 0);
    }
}
