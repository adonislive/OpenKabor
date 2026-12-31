#include "EQMisc.h"   // g_LocaleIndex
#include "dinput.h"   // the DIK_ scan codes
extern "C" int g_0x00799770; // languageId; C, decided for this address
extern int g_0x0080931c; // SHIFTisPressed (ESI)
extern int g_0x0080932c; // ALTisPressed   (EDI)
// 0x00524e76 ConvertScanCodeToChar
extern "C" char g_0x006254e8[];  // shift table
extern "C" char g_0x00809330[];  // alt table
extern "C" char g_0x006253e8[];  // normal table

int __cdecl ConvertScanCodeToChar(int scanCode)   // 0x00524e76
{
    int charValue = 0;
    if (0x100 < scanCode) {
        return charValue;
    }
    switch (scanCode) {
    case DIK_1: case DIK_2: case DIK_3: case DIK_4: case DIK_5: case DIK_6:
    case DIK_7: case DIK_8: case DIK_9: case DIK_0: case DIK_MINUS: case DIK_EQUALS: case DIK_BACK:
    case DIK_Q: case DIK_W: case DIK_E: case DIK_R: case DIK_T: case DIK_Y: case DIK_U:
    case DIK_I: case DIK_O: case DIK_P: case DIK_LBRACKET: case DIK_RBRACKET:
    case DIK_A: case DIK_S: case DIK_D: case DIK_F: case DIK_G: case DIK_H: case DIK_J:
    case DIK_K: case DIK_L: case DIK_SEMICOLON: case DIK_APOSTROPHE: case DIK_GRAVE:
    case DIK_BACKSLASH: case DIK_Z: case DIK_X: case DIK_C: case DIK_V: case DIK_B: case DIK_N:
    case DIK_M: case DIK_COMMA: case DIK_PERIOD: case DIK_SLASH:
    case DIK_SPACE:
    case DIK_KANA:
    case DIK_ABNT_C1:
    case DIK_CONVERT:
    case DIK_NOCONVERT:
    case DIK_YEN: case DIK_ABNT_C2:
    case DIK_NUMPADEQUALS:
    case DIK_PREVTRACK: case DIK_AT: case DIK_COLON: case DIK_UNDERLINE: case DIK_KANJI: case DIK_STOP: case DIK_AX:
    case DIK_NUMPADCOMMA:
    case DIK_DIVIDE:
        if (g_0x0080931c != 0) {
            charValue = g_0x006254e8[scanCode];
        } else if (g_0x0080932c == 2) {
            charValue = g_0x00809330[scanCode];
        } else {
            charValue = g_0x006253e8[scanCode];
        }
        break;
    }
    if (g_LocaleIndex != 0 && charValue == 0) {
        switch (scanCode) {
        case DIK_MULTIPLY:
        case DIK_SUBTRACT:
        case DIK_ADD:
        case DIK_DECIMAL:
        case DIK_DIVIDE:
            if (g_0x0080931c != 0) {
                charValue = g_0x006254e8[scanCode];
            } else if (g_0x0080932c == 2) {
                charValue = g_0x00809330[scanCode];
            } else {
                charValue = g_0x006253e8[scanCode];
            }
            break;
        }
    }
    return charValue;
}
