// COMPILE_FLAGS: /O2
// UI: the pictures of the ready-made buttons; their names follow in the DLL.
#include "UI.h"

UIButtonImages standardButtons[5] = {   // 0x100550e8 (our name): the pictures of the ready-made buttons, by the UISTANDARD_ words
    { L"sbutton1.bmp", L"sbutton2.bmp", L"sbutton3.bmp" },
    { L"mbutton1.bmp", L"mbutton2.bmp", L"mbutton3.bmp" },
    { L"button1.bmp", L"button2.bmp", L"button3.bmp" },
    { L"eqbutton1.bmp", L"eqbutton2.bmp", L"eqbutton3.bmp" },
    { L"lsb1.bmp", L"lsb3.bmp", L"lsb2.bmp" },
};
