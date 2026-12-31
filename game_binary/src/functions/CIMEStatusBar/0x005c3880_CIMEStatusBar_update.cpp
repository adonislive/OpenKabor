#include "CIMEManager.h"

// 0x005c3880 CIMEStatusBar::update (MMOBUGS EQClasses.h:2392): reads the window's IME conversion status (ImmGetContext 0x005c5f48,
// ImmGetConversionStatus 0x005c5f54, ImmReleaseContext 0x005c5f36) and passes it to the handler for the input language (CIMEManager::getInputLanguage
// 0x005a8d30: 5 handleChineseSimplifiedStatusChange 0x005c3960, 4 handleChineseTraditionalStatusChange 0x005c39c0, 6
// handleJapaneseStatusChange 0x005c39d0, 3 handleKoreanStatusChange 0x005c3a60), then places the window (repositionStatusWindow
// 0x005c3ac0); returns 1 when the window has no IME context, else 0

extern "C" void* __stdcall ImmGetContext(void* hwnd);
extern "C" int __stdcall ImmGetConversionStatus(void* himc, int* lpStatus, int* lpOptions);
extern "C" int __stdcall ImmReleaseContext(void* hwnd, void* himc);


#pragma optimize("t", on)

#include "CIMEStatusBar.h"
int CIMEStatusBar::update()   // 0x005c3880
{
    void* hImc = ImmGetContext(hwnd);   // 0x005c5f48
    if (hImc) {
        int conversionStatus, conversionOptions;
        ImmGetConversionStatus(hImc, &conversionStatus, &conversionOptions);   // 0x005c5f54
        ImmReleaseContext(hwnd, hImc);   // 0x005c5f36

        int imeMode = Manager->getInputLanguage(); // 0x005a8d30
        switch (imeMode) {
            case 5:
                handleChineseSimplifiedStatusChange(conversionStatus); // 0x005c3960
                repositionStatusWindow(); // 0x005c3ac0
                return 0;
            case 4:
                handleChineseTraditionalStatusChange(conversionStatus); // 0x005c39c0
                repositionStatusWindow(); // 0x005c3ac0
                return 0;
            case 6:
                handleJapaneseStatusChange(conversionStatus); // 0x005c39d0
                repositionStatusWindow(); // 0x005c3ac0
                return 0;
            case 3:
                handleKoreanStatusChange(conversionStatus); // 0x005c3a60
                break;
        }
        repositionStatusWindow(); // 0x005c3ac0
        return 0;
    }
    return 1;
}
#pragma optimize("", on)
