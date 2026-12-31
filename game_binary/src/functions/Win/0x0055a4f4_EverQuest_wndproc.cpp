#include "EQPlayer.h"
#include <string.h>  // strlen (the real C runtime header)
#include "CIMEManager.h"
// 0x0055a4f4 EverQuest_wndproc

// ---- member functions at fixed addresses ----
#include "CDisplay.h"

#include "StringTable.h"

#include "CEverQuest.h"
#include "EQMisc.h"   // g_bNewUI

// ---- DirectInput device vtable ----
struct DIVtbl_wp {
    int (__stdcall *slot[7])();        // 0x00..0x18
    int (__stdcall *Acquire)(void*);   // 0x1c
};
struct DIDevice_wp { DIVtbl_wp* vtbl; };

// ---- data globals ----
extern "C" unsigned char g_0x008092d8;             // is_new_ui
extern "C" DIDevice_wp* g_0x008092e4;     // mouse device; kept on its stand-in on purpose: the SDK type (IDirectInputDevice8A*, src/include/dinput.h) needs windows.h, whose prototypes clash with this file's own int-typed Win32 prototypes (the game's link names take these handles as int); measured
extern "C" DIDevice_wp* g_0x008092e0;     // keyboard device; kept on its stand-in on purpose: the SDK type (IDirectInputDevice8A*, src/include/dinput.h) needs windows.h, whose prototypes clash with this file's own int-typed Win32 prototypes (the game's link names take these handles as int); measured
extern "C" int g_0x00799770;  // languageId
extern "C" int g_0x00798540;   // g_HWnd / g_EverQuestinfo (EQMisc.h): the int at 0x00798540, which also starts the _EverQuestinfo object

// ---- direct-call free functions ----
void __cdecl EmptyFunction(void);   // definer's C++ declaration; 0x0043777e
extern "C" void do_quit(EQPlayer* self, char* msg);          // 0x004fa8c5; quit_or_exit (noreturn)
class Util {   // the definer's class (?IsVoiceRecognitionInitialized@Util@@QAEHXZ, 0x00558337)
public:
    int IsVoiceRecognitionInitialized();   // 0x00558337
};
extern "C" int __cdecl clearDictationData(int, int, int);      // 0x0055837f
int __cdecl toggleVoiceRecognitionMicrophone(int arg);   // definer's C++ declaration; 0x00558317
int __cdecl ExecuteCmd(int nCmd, int Down, int keyId);   // definer's C++ declaration; 0x0054050c
extern "C" int __cdecl setDictationText(int, int, int, int); // 0x00558343
extern "C" int __cdecl DictSetWords(int);                // 0x005583b7

// ---- indirect IAT function-pointer globals ----
extern "C" __declspec(dllimport) int __stdcall ValidateRect(int, int);              // 0x005e3248 ValidateRect
extern "C" __declspec(dllimport) int __stdcall SetCursor(int);                   // 0x005e328c SetCursor
extern "C" __declspec(dllimport) int __stdcall SetForegroundWindow(int);                   // 0x005e3250 SetForegroundWindow
extern "C" __declspec(dllimport) int __stdcall SetFocus(int);                   // 0x005e3270 SetFocus
extern "C" __declspec(dllimport) int __stdcall SetCapture(int);                   // 0x005e3260 SetCapture
extern "C" __declspec(dllimport) int __stdcall DefWindowProcA(int, int, int, int);    // 0x005e324c DefWindowProcA
extern int g_0x006257f8; // initialized to 1, no source names it: on message 2 (WM_DESTROY) a nonzero value skips EmptyFunction 0x0043777e
extern "C" int g_0x00807e6c;  // global_win
#include "EQGfx_Dx8.h"   // t3dChangeDeviceResolution, t3dSetMode
extern char g_0x00799b8c;   // 0x00799b8c (the block; uses below at offsets into it)

int __stdcall EverQuest_wndproc(struct HWND__* hWnd, unsigned int message, unsigned int wParam, long lParam)   // 0x0055a4f4
{
    union { int (Util::*m)(); int (__cdecl* f)(); } vr;   // 0x00558337: the member, called as before (no ECX set)
    vr.m = &Util::IsVoiceRecognitionInitialized;
    if (g_bNewUI != 0 && g_pImeManager != 0 &&   // 0x00809dc0
        g_pImeManager->handleWndProc(message, wParam, lParam) == 0) // 0x00809dc0; 0x005a8690
        goto ret_zero;

    if (g_pEverQuest != 0) {
        if (g_pDisplay->is_3dON() != 0) { // 0x004a3ca8
            switch (message) {
            case 2:
                if (g_0x006257f8 != 0)
                    goto ret_zero;
                EmptyFunction();   // 0x0043777e
                goto ret_zero;
            case 3:
                goto ret_zero;
            case 5:
                goto ret_zero;
            case 0xf:
                ValidateRect((int)hWnd, 0); // 0x005e3248
                goto ret_zero;
            case 0x10:
                do_quit(g_pSelf, " ");   // 0x004fa8c5; 0x005fbefc
                goto ret_zero;
            case 0xd:
            case 0x46:
            case 0x47:
            case 0x83:
            case 0x85:
                SetForegroundWindow(g_0x00807e6c); // 0x005e3250
                SetFocus(g_0x00807e6c); // 0x005e3270
                SetCapture(g_0x00807e6c); // 0x005e3260
                g_DI8Mouse->vtbl->Acquire(g_DI8Mouse);   // 0x008092e4
                g_DI8Keyboard->vtbl->Acquire(g_DI8Keyboard);   // 0x008092e0
                goto ret_zero;
            case 0x20:
                SetCursor(0); // 0x005e328c
                return 1;
            case 0x218:
                if (wParam != 0)
                    goto ret_zero;
                return 0x424d5144;
            case 0x4c8:
                if (vr.f() == 0)
                    goto ret_zero;
                if (g_pEverQuest == 0)
                    goto ret_zero;
                if (toggleVoiceRecognitionMicrophone(g_HWnd) != 0)   // 0x00558317
                    g_pEverQuest->dsp_chat((char*)((int)g_pStringTable->getString(STR_VOICE_RECOGNITION_MICROPHONE_ON, 0))); // 0x007f9490; 0x00550efe ; 0x005380fd
                else
                    g_pEverQuest->dsp_chat((char*)((int)g_pStringTable->getString(STR_VOICE_RECOGNITION_MICROPHONE_OFF, 0))); // 0x007f9490; 0x00550efe ; 0x005380fd
                goto ret_zero;
            case 0x4c9:
                if (vr.f() == 0)
                    goto ret_zero;
                if (g_pEverQuest == 0)
                    goto ret_zero;
                clearDictationData(0, 0x0fffffff, 0);   // 0x0055837f
                goto ret_zero;
            case 0x100:
                if (wParam != 0xd)
                    goto ret_zero;
                if (g_LocaleIndex == 0)
                    goto ret_zero;
                if (g_pEverQuest->TypingMode() != 0 && // 0x0054042d
                    g_pEverQuest->TypingMode() != 2) // 0x0054042d
                    goto ret_zero;
                ExecuteCmd(0xce, 1, 0);   // 0x0054050c
                goto ret_zero;
            case 0x4cb:
                if (vr.f() == 0)
                    goto ret_zero;
                if (g_pEverQuest == 0)
                    goto ret_zero;
                DictSetWords((int)((char*)&g_0x00799b8c + 1));   // 0x005583b7; 0x00799b8d
                goto ret_zero;
            case 0x4642:
                if (wParam != 0x4242)
                    goto ret_zero;
                t3dChangeDeviceResolution(lParam);   // 0x007f98a0
                goto ret_zero;
            case 0x4643:
                if (wParam != 0x4243)
                    goto ret_zero;
                g_pDisplay->RealRender_World(); // 0x004aaa1b
                goto ret_zero;
            case 0x4644:
                if (wParam != 0x4244)
                    goto ret_zero;
                t3dSetMode(*(int*)lParam, *(int*)(lParam + 4),   // 0x007f9be8
                             *(int*)(lParam + 8), *(int*)(lParam + 0xc));
                goto ret_zero;
            case 0x4ca: {
                if (vr.f() == 0)
                    goto ret_zero;
                if (g_pEverQuest == 0)
                    goto ret_zero;
                char* str = g_pEverQuest->InputBuffer;
                setDictationText(0, strlen(str), (int)str, 0);  // 0x00558343; 0x005c69d0
                goto ret_zero;
            }
            }
        } else {
            if (message == 0x4642) {
                if (wParam == 0x4242)
                    t3dChangeDeviceResolution(lParam);   // 0x007f98a0
            } else if (message == 0x4643 && wParam == 0x4243) {
                g_pDisplay->RealRender_World(); // 0x004aaa1b
            }
        }
    }
    return DefWindowProcA((int)hWnd, message, wParam, lParam); // 0x005e324c
ret_zero:
    return 0;
}
