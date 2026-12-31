// 0x0042ca66 COptionsWnd_SetBagOptions
void __cdecl SaveToUIIniFile(char* section, char* key, char* value);   // definer's C++ declaration; 0x004374fa
#include "CXStr.h"
typedef char* (__cdecl *SaveUI_ca66)(const char*, const char*, const char*);
#include "COptionsWnd.h"
void COptionsWnd::SetBagOptions(int value, int paramId)   // 0x0042ca66
{
    CXStr keyStr;
    CXStr valStr;
    ((CXStr*)(&valStr.rep))->PrintString("%d", value);   // 0x005fb348
    int bag = 0;
    do {
        int slot = 0;
        do {
            if (bag == 0) {
                if (slot == 8) break;
                ((CXStr*)(&keyStr.rep))->PrintString("BagInv%d", slot + 1);   // 0x005fcb7c
            } else if (bag == 1) {
                if (slot == 8) break;
                ((CXStr*)(&keyStr.rep))->PrintString("BagBank%d", slot + 1);   // 0x005fcb70
            } else if (bag == 2) {
                ((CXStr*)(&keyStr.rep))->PrintString("BagTrade%d", slot + 1);   // 0x005fcb64
            } else if (bag == 3) {
                if (slot == 8) break;
                ((CXStr*)(&keyStr.rep))->PrintString("BagWorld%d", 4);   // 0x005fcb58
            } else if (bag == 4) {
                if (slot == 8) break;
                ((CXStr*)(&keyStr.rep))->PrintString("BagViewPC%d", 5);   // 0x005fcb4c
            } else if (bag == 5) {
                if (slot == 8) break;
                ((CXStr*)(&keyStr.rep))->PrintString("BagViewPCBank%d", 6);   // 0x005fcb3c
            }
            switch (paramId) {
            case 0:
                ((SaveUI_ca66)SaveToUIIniFile)(((CXStr*)(&keyStr))->operator char*(), "Delay", ((CXStr*)(&valStr))->operator char*()); // 0x004374fa; 0x00577e80; cast kept on purpose (measured): without it the argument types do not match the declaration (C2664); 0x005fdca0
                break;
            case 1:
                ((SaveUI_ca66)SaveToUIIniFile)(((CXStr*)(&keyStr))->operator char*(), "Duration", ((CXStr*)(&valStr))->operator char*()); // 0x004374fa; 0x00577e80; cast kept on purpose (measured): without it the argument types do not match the declaration (C2664); 0x005fdca8
                break;
            case 2:
                ((SaveUI_ca66)SaveToUIIniFile)(((CXStr*)(&keyStr))->operator char*(), "Alpha", ((CXStr*)(&valStr))->operator char*()); // 0x004374fa; 0x00577e80; cast kept on purpose (measured): without it the argument types do not match the declaration (C2664); 0x005fdcb4
                break;
            case 3:
                ((SaveUI_ca66)SaveToUIIniFile)(((CXStr*)(&keyStr))->operator char*(), "FadeToAlpha", ((CXStr*)(&valStr))->operator char*()); // 0x004374fa; 0x00577e80; cast kept on purpose (measured): without it the argument types do not match the declaration (C2664); 0x005fdcbc
                break;
            }
            slot++;
        } while (slot < 16);
        bag++;
    } while (bag < 6);
}
