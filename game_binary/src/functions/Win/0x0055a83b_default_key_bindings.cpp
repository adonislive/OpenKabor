#include "EQMisc.h"   // g_bNewUI
#include "dinput.h"   // the DIK_ scan codes
extern "C" unsigned char g_0x00798588[];   // container of the data around 0x00798588
// 0x0055a83b default_key_bindings
// The form: a declared array symbol with an index.
// Pointer-walk rebases to upper; declared-symbol index anchors IV at &g[0]=middle.
// Index i counts UP (-> pointer eax), separate count counts DOWN (-> edx dec;jnz).

extern "C" char g_0x007985e8;
extern "C" int g_0x007cd84c[];
extern "C" int g_0x007cdc4c[];
extern "C" unsigned char g_0x008092d8;

void default_key_bindings()   // 0x0055a83b
{
    g_mouse_y_invert = 0;   // 0x007985e8
    g_mouse_sensitivity = 4;   // 0x0079858a

    int i = 0;
    int count = 0x100;
    do {
        g_AlternateKeyMap[i - 256] |= -1;   // 0x007cdc4c
        g_AlternateKeyMap[i] |= -1;   // 0x007cdc4c
        g_AlternateKeyMap[i + 256] &= 0;   // 0x007cdc4c
        i++;
    } while (--count);

    // Key-map values: a DIK_ scan code, plus 0x10000000 shift / 0x20000000 ctrl / 0x40000000 alt (the bits
    // renderKeyBindingText reads, 28 / 29 / 30).
    g_PrimaryKeyMap[1] = DIK_NUMLOCK;   // 0x007cd84c
    g_PrimaryKeyMap[2] = DIK_SPACE;   // 0x007cd84c
    g_PrimaryKeyMap[3] = DIK_NUMPAD8;   // 0x007cd84c
    g_PrimaryKeyMap[4] = DIK_NUMPAD2;   // 0x007cd84c
    g_PrimaryKeyMap[5] = DIK_NUMPAD6;   // 0x007cd84c
    g_PrimaryKeyMap[6] = DIK_NUMPAD4;   // 0x007cd84c
    g_PrimaryKeyMap[7] = DIK_F12;   // 0x007cd84c
    g_AlternateKeyMap[3] = DIK_UP;   // 0x007cdc4c
    g_AlternateKeyMap[4] = DIK_DOWN;   // 0x007cdc4c
    g_AlternateKeyMap[5] = DIK_RIGHT;   // 0x007cdc4c
    g_AlternateKeyMap[6] = DIK_LEFT;   // 0x007cdc4c
    g_PrimaryKeyMap[8] = DIK_A;   // 0x007cd84c
    g_PrimaryKeyMap[9] = DIK_C;   // 0x007cd84c
    g_PrimaryKeyMap[10] = DIK_D;   // 0x007cd84c
    g_PrimaryKeyMap[11] = DIK_H;   // 0x007cd84c
    g_PrimaryKeyMap[12] = DIK_I;   // 0x007cd84c
    g_PrimaryKeyMap[13] = DIK_T;   // 0x007cd84c
    g_PrimaryKeyMap[14] = DIK_U;   // 0x007cd84c
    g_PrimaryKeyMap[65] = 0x20000000 | DIK_A;   // 0x007cd84c
    g_PrimaryKeyMap[64] = 0x20000000 | DIK_B;   // 0x007cd84c
    g_PrimaryKeyMap[66] = 0x20000000 | DIK_C;   // 0x007cd84c
    g_PrimaryKeyMap[67] = 0x20000000 | DIK_O;   // 0x007cd84c
    g_PrimaryKeyMap[68] = 0x20000000 | DIK_M;   // 0x007cd84c
    g_PrimaryKeyMap[69] = 0x20000000 | DIK_W;   // 0x007cd84c
    g_PrimaryKeyMap[70] = 0x20000000 | DIK_I;   // 0x007cd84c
    g_PrimaryKeyMap[71] = 0x20000000 | DIK_D;   // 0x007cd84c
    g_PrimaryKeyMap[72] = 0x20000000 | DIK_X;   // 0x007cd84c
    g_PrimaryKeyMap[73] = 0x20000000 | DIK_S;   // 0x007cd84c
    g_PrimaryKeyMap[74] = 0x20000000 | DIK_R;   // 0x007cd84c
    g_PrimaryKeyMap[75] = 0x10000000 | DIK_MINUS;   // 0x007cd84c
    g_PrimaryKeyMap[76] = 0x10000000 | DIK_EQUALS;   // 0x007cd84c
    g_PrimaryKeyMap[87] = DIK_APOSTROPHE;   // 0x007cd84c
    g_PrimaryKeyMap[88] = 0x10000000 | DIK_SEMICOLON;   // 0x007cd84c
    g_PrimaryKeyMap[129] = DIK_SEMICOLON;   // 0x007cd84c
    g_PrimaryKeyMap[15] = DIK_NUMPAD9;   // 0x007cd84c
    g_PrimaryKeyMap[16] = DIK_NUMPAD3;   // 0x007cd84c
    g_PrimaryKeyMap[17] = DIK_NUMPAD5;   // 0x007cd84c
    g_PrimaryKeyMap[18] = DIK_NUMPAD7;   // 0x007cd84c
    g_PrimaryKeyMap[19] = DIK_NUMPAD1;   // 0x007cd84c
    g_PrimaryKeyMap[20] = DIK_F9;   // 0x007cd84c
    g_PrimaryKeyMap[21] = DIK_F10;   // 0x007cd84c
    g_AlternateKeyMap[15] = DIK_PRIOR;   // 0x007cdc4c
    g_AlternateKeyMap[16] = DIK_NEXT;   // 0x007cdc4c
    g_AlternateKeyMap[17] = DIK_HOME;   // 0x007cdc4c
    g_AlternateKeyMap[18] = DIK_INSERT;   // 0x007cdc4c
    g_AlternateKeyMap[19] = DIK_DELETE;   // 0x007cdc4c
    g_PrimaryKeyMap[111] = 0x40000000 | DIK_NUMPAD8;   // 0x007cd84c
    g_PrimaryKeyMap[112] = 0x40000000 | DIK_NUMPAD2;   // 0x007cd84c
    g_PrimaryKeyMap[113] = 0x40000000 | DIK_NUMPAD6;   // 0x007cd84c
    g_PrimaryKeyMap[114] = 0x40000000 | DIK_NUMPAD4;   // 0x007cd84c
    g_PrimaryKeyMap[115] = 0x40000000 | DIK_NUMPAD9;   // 0x007cd84c
    g_PrimaryKeyMap[116] = 0x40000000 | DIK_NUMPAD3;   // 0x007cd84c
    g_AlternateKeyMap[111] = 0x40000000 | DIK_UP;   // 0x007cdc4c
    g_AlternateKeyMap[112] = 0x40000000 | DIK_DOWN;   // 0x007cdc4c
    g_AlternateKeyMap[113] = 0x40000000 | DIK_RIGHT;   // 0x007cdc4c
    g_AlternateKeyMap[114] = 0x40000000 | DIK_LEFT;   // 0x007cdc4c
    g_AlternateKeyMap[115] = 0x40000000 | DIK_PRIOR;   // 0x007cdc4c
    g_AlternateKeyMap[116] = 0x40000000 | DIK_NEXT;   // 0x007cdc4c
    g_PrimaryKeyMap[22] = DIK_F1;   // 0x007cd84c
    g_PrimaryKeyMap[23] = DIK_F2;   // 0x007cd84c
    g_PrimaryKeyMap[24] = DIK_F3;   // 0x007cd84c
    g_PrimaryKeyMap[25] = DIK_F4;   // 0x007cd84c
    g_PrimaryKeyMap[26] = DIK_F5;   // 0x007cd84c
    g_PrimaryKeyMap[27] = DIK_F6;   // 0x007cd84c
    g_PrimaryKeyMap[28] = DIK_F7;   // 0x007cd84c
    g_PrimaryKeyMap[29] = DIK_F8;   // 0x007cd84c
    g_PrimaryKeyMap[31] = DIK_1;   // 0x007cd84c
    g_PrimaryKeyMap[32] = DIK_2;   // 0x007cd84c
    g_PrimaryKeyMap[33] = DIK_3;   // 0x007cd84c
    g_PrimaryKeyMap[34] = DIK_4;   // 0x007cd84c
    g_PrimaryKeyMap[35] = DIK_5;   // 0x007cd84c
    g_PrimaryKeyMap[36] = DIK_6;   // 0x007cd84c
    g_PrimaryKeyMap[37] = DIK_7;   // 0x007cd84c
    g_PrimaryKeyMap[38] = DIK_8;   // 0x007cd84c
    g_PrimaryKeyMap[39] = DIK_9;   // 0x007cd84c
    g_PrimaryKeyMap[40] = DIK_0;   // 0x007cd84c
    g_PrimaryKeyMap[41] = 0x10000000 | DIK_1;   // 0x007cd84c
    g_PrimaryKeyMap[42] = 0x10000000 | DIK_2;   // 0x007cd84c
    g_PrimaryKeyMap[43] = 0x10000000 | DIK_3;   // 0x007cd84c
    g_PrimaryKeyMap[44] = 0x10000000 | DIK_4;   // 0x007cd84c
    g_PrimaryKeyMap[45] = 0x10000000 | DIK_5;   // 0x007cd84c
    g_PrimaryKeyMap[46] = 0x10000000 | DIK_6;   // 0x007cd84c
    g_PrimaryKeyMap[47] = 0x10000000 | DIK_7;   // 0x007cd84c
    g_PrimaryKeyMap[48] = 0x10000000 | DIK_8;   // 0x007cd84c
    g_PrimaryKeyMap[49] = 0x10000000 | DIK_9;   // 0x007cd84c
    g_PrimaryKeyMap[50] = 0x10000000 | DIK_0;   // 0x007cd84c
    g_PrimaryKeyMap[51] = 0x40000000 | DIK_1;   // 0x007cd84c
    g_PrimaryKeyMap[52] = 0x40000000 | DIK_2;   // 0x007cd84c
    g_PrimaryKeyMap[53] = 0x40000000 | DIK_3;   // 0x007cd84c
    g_PrimaryKeyMap[54] = 0x40000000 | DIK_4;   // 0x007cd84c
    g_PrimaryKeyMap[55] = 0x40000000 | DIK_5;   // 0x007cd84c
    g_PrimaryKeyMap[56] = 0x40000000 | DIK_6;   // 0x007cd84c
    g_PrimaryKeyMap[57] = 0x40000000 | DIK_7;   // 0x007cd84c
    g_PrimaryKeyMap[58] = 0x40000000 | DIK_8;   // 0x007cd84c
    g_PrimaryKeyMap[79] = 0x10000000 | DIK_NUMPAD8;   // 0x007cd84c
    g_PrimaryKeyMap[80] = 0x10000000 | DIK_NUMPAD2;   // 0x007cd84c
    g_PrimaryKeyMap[82] = 0x10000000 | DIK_NUMPAD6;   // 0x007cd84c
    g_PrimaryKeyMap[81] = 0x10000000 | DIK_NUMPAD4;   // 0x007cd84c
    g_AlternateKeyMap[79] = 0x10000000 | DIK_UP;   // 0x007cdc4c
    g_AlternateKeyMap[80] = 0x10000000 | DIK_DOWN;   // 0x007cdc4c
    g_AlternateKeyMap[82] = 0x10000000 | DIK_RIGHT;   // 0x007cdc4c
    g_AlternateKeyMap[81] = 0x10000000 | DIK_LEFT;   // 0x007cdc4c
    g_PrimaryKeyMap[127] = 0x10000000 | DIK_INSERT;   // 0x007cd84c
    g_PrimaryKeyMap[128] = 0x10000000 | DIK_DELETE;   // 0x007cd84c
    g_PrimaryKeyMap[83] = 0x10000000 | DIK_NUMPAD7;   // 0x007cd84c
    g_PrimaryKeyMap[85] = 0x10000000 | DIK_NUMPAD9;   // 0x007cd84c
    g_PrimaryKeyMap[86] = 0x10000000 | DIK_NUMPAD3;   // 0x007cd84c
    g_PrimaryKeyMap[84] = 0x10000000 | DIK_NUMPAD1;   // 0x007cd84c
    g_AlternateKeyMap[83] = 0x10000000 | DIK_HOME;   // 0x007cdc4c
    g_AlternateKeyMap[85] = 0x10000000 | DIK_PRIOR;   // 0x007cdc4c
    g_AlternateKeyMap[86] = 0x10000000 | DIK_NEXT;   // 0x007cdc4c
    g_AlternateKeyMap[84] = 0x10000000 | DIK_END;   // 0x007cdc4c
    g_PrimaryKeyMap[59] = DIK_R;   // 0x007cd84c
    g_PrimaryKeyMap[60] = DIK_TAB;   // 0x007cd84c
    g_PrimaryKeyMap[61] = 0x10000000 | DIK_TAB;   // 0x007cd84c
    g_PrimaryKeyMap[100] = 0x20000000 | DIK_T;   // 0x007cd84c
    g_PrimaryKeyMap[130] = DIK_SLASH;   // 0x007cd84c
    g_PrimaryKeyMap[30] = DIK_F11;   // 0x007cd84c
    g_PrimaryKeyMap[62] = DIK_GRAVE;   // 0x007cd84c
    g_PrimaryKeyMap[78] = DIK_SUBTRACT;   // 0x007cd84c
    g_PrimaryKeyMap[77] = DIK_ADD;   // 0x007cd84c
    g_PrimaryKeyMap[63] = DIK_TAB;   // 0x007cd84c
    g_PrimaryKeyMap[89] = 0x40000000 | DIK_L;   // 0x007cd84c
    g_PrimaryKeyMap[90] = 0x40000000 | DIK_Y;   // 0x007cd84c
    g_PrimaryKeyMap[91] = 0x40000000 | DIK_P;   // 0x007cd84c
    g_PrimaryKeyMap[92] = 0x40000000 | DIK_T;   // 0x007cd84c
    g_PrimaryKeyMap[93] = 0x40000000 | DIK_S;   // 0x007cd84c
    g_PrimaryKeyMap[94] = 0x40000000 | DIK_B;   // 0x007cd84c
    g_PrimaryKeyMap[95] = 0x40000000 | DIK_H;   // 0x007cd84c
    g_PrimaryKeyMap[96] = 0x40000000 | DIK_C;   // 0x007cd84c
    g_PrimaryKeyMap[97] = 0x40000000 | DIK_M;   // 0x007cd84c
    g_PrimaryKeyMap[98] = DIK_V;   // 0x007cd84c
    g_PrimaryKeyMap[99] = 0x40000000 | DIK_I;   // 0x007cd84c
    g_PrimaryKeyMap[107] = 0x40000000 | DIK_A;   // 0x007cd84c
    g_PrimaryKeyMap[101] = 0x40000000 | DIK_F;   // 0x007cd84c
    g_PrimaryKeyMap[102] = 0x40000000 | DIK_F1;   // 0x007cd84c
    g_PrimaryKeyMap[103] = 0x40000000 | DIK_O;   // 0x007cd84c
    g_PrimaryKeyMap[105] = 0x40000000 | DIK_W;   // 0x007cd84c
    g_PrimaryKeyMap[108] = 0x40000000 | DIK_D;   // 0x007cd84c
    g_PrimaryKeyMap[109] = 0x40000000 | DIK_R;   // 0x007cd84c
    g_PrimaryKeyMap[110] = 0x40000000 | DIK_K;   // 0x007cd84c

    if (g_bNewUI) {
        g_PrimaryKeyMap[117] = DIK_F;   // 0x007cd84c
        g_PrimaryKeyMap[118] = DIK_Z;   // 0x007cd84c
        g_PrimaryKeyMap[119] = DIK_G;   // 0x007cd84c
        g_PrimaryKeyMap[123] = 0x40000000 | DIK_X;   // 0x007cd84c
        g_PrimaryKeyMap[124] = DIK_DIVIDE;   // 0x007cd84c
        g_PrimaryKeyMap[125] = DIK_ADD;   // 0x007cd84c
        g_PrimaryKeyMap[126] = DIK_NUMPAD0;   // 0x007cd84c
    }
}
