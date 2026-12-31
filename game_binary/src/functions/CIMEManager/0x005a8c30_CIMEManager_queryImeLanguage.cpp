// 0x005a8c30 CIMEManager::queryImeLanguage (MMOBUGS; our earlier name: GetLanguageIDFromKeyboardLayout): the keyboard layout's language,
// 0 English, 1 French, 2 German, 3 Korean, 4 / 5 Chinese, 6 Japanese
extern "C" __declspec(dllimport) int __stdcall GetKeyboardLayout(int); // 0x005e32b8 GetKeyboardLayout

#pragma optimize("t", on)
#include "CIMEManager.h"
int CIMEManager::queryImeLanguage() const   // 0x005a8c30
{
    int v = GetKeyboardLayout(0) & 0xffff; // 0x005e32b8
    if (v <= 0xc0c) {
        if (v == 0xc0c) goto LAB_ret1;
        if (v <= 0x807) {
            if (v == 0x807) goto LAB_ret2;
            if (v <= 0x40c) {
                if (v == 0x40c) goto LAB_ret1;
                goto LAB_leafA;
            }
            switch (v) {
            case 0x411: goto LAB_ret6;
            case 0x412: goto LAB_ret3;
            case 0x804: goto LAB_ret5;
            }
            return 0;
        }
        switch (v) {
        case 0x809: return 0;
        case 0x80c: goto LAB_ret1;
        case 0x812: goto LAB_ret3;
        case 0xc04: goto LAB_ret4;
        case 0xc07: goto LAB_ret2;
        case 0xc09: return 0;
        }
        return 0;
    }
    if (v > 0x140c) return 0;
    if (v == 0x140c) goto LAB_ret1;
    if (v <= 0x100c) {
        if (v == 0x100c) goto LAB_ret1;
        switch (v) {
        case 0x1004: goto LAB_ret5;
        case 0x1007: goto LAB_ret2;
        case 0x1009: return 0;
        }
        return 0;
    }
    if (v != 0x140c) {
        switch (v) {
        case 0x1407: goto LAB_ret2;
        case 0x1409: return 0;
        }
        return 0;
    }
    goto LAB_ret1;
LAB_leafA:
    switch (v) {
    case 0x404: goto LAB_ret4;
    case 0x407: goto LAB_ret2;
    case 0x409: return 0;
    }
    return 0;
LAB_ret6:
    return 6;
LAB_ret3:
    return 3;
LAB_ret4:
    return 4;
LAB_ret5:
    return 5;
LAB_ret2:
    return 2;
LAB_ret1:
    return 1;
}
#pragma optimize("", on)
