// COMPILE_FLAGS: /Og /Oy
// 0x005a8690 CIMEManager::handleWndProc (MMOBUGS; our earlier name: handleInputComposition_operator__): dispatches the window's IME messages
#include <ctype.h>  // iscntrl (the real C runtime header)
extern "C" __declspec(dllimport) int __stdcall MultiByteToWideChar(unsigned int, unsigned long, const char*, int, unsigned short*, int);



#pragma optimize("t", on)

#include "CIMEManager.h"
int CIMEManager::handleWndProc(unsigned int msg, unsigned int wParam, long lParam)   // 0x005a8690
{
    int result = 0;
    volatile unsigned int& vw = wParam;
    if (msg <= 0x10e) {
        if (msg != 0x10e) {
            switch (msg) {
            case 0x102: {
                int w = wParam;
                if (iscntrl(w))  // 0x005c8622
                    break;
                ((char*)&wParam)[0] = (char)w;
                ((char*)&wParam)[1] = 0;
                MultiByteToWideChar(0, 0, (char*)&wParam, 2, (unsigned short*)&msg, 4);
                handleAddChar(msg); // 0x005a88f0
                break;
            }
            case 0x10d:
                handleStartComposition();   // 0x005a8950 (was ((CIMEMgr3_v*)this)->CancelComposition(); the other site below calls handleEndComposition 0x005a8950, the same code)
                break;
            case 0x100:
                result = handleSpecialKeyInput(wParam); // 0x005a8a10
                break;
            case 0x50:
                break;
            default:
                result = 1;
                break;
            }
        } else {
            handleEndComposition();   // 0x005a8950
        }
    } else {
        switch (msg) {
        case 0x282: {
            switch ((unsigned int)wParam) {
            case 5: handleOpenCandidates(); break; // 0x005a8980
            case 3: handleChangeCandidates(); break; // 0x005a89b0
            case 4: handleCloseCandidates(); break; // 0x005a89d0
            case 6:
            case 8: handleImeStatusChanged(); break; // 0x005a89f0
            default: result = 1; break;
            }
            break;
        }
        case 0x10f:
            handleInputComposition(*(volatile int*)&lParam); // 0x005a8920
            break;
        case 0x286: {
            int w = vw;
            if (iscntrl(w))  // 0x005c8622
                break;
            handleAddChar(w); // 0x005a88f0
            break;
        }
        case 0x283:
            break;
        default:
            result = 1;
            break;
        }
    }
    return result;
}
#pragma optimize("", on)
