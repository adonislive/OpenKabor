extern int g_0x007cd858; // best guess: STRAFE_LEFT_KEY
extern int g_0x007cd85c; // best guess: STRAFE_RIGHT_KEY
extern int g_0x007cd860; // best guess: TURN_RIGHT_KEY
extern int g_0x007cd864; // best guess: TURN_LEFT_KEY
extern int g_0x007cd894; // best guess: GUILD_WINDOW_KEY
extern int g_0x007cd898; // best guess: OPTIONS_WINDOW_KEY
extern int g_0x007cd990; // best guess: ALT_TURN_LEFT
extern int g_0x007cd994; // best guess: ALT_TURN_RIGHT
extern int g_0x007cdc58; // best guess: UP_ARROW_KEY
extern int g_0x007cdc5c; // best guess: DOWN_ARROW_KEY
extern int g_0x007cdc60; // best guess: RIGHT_ARROW_KEY
extern int g_0x007cdc64; // best guess: LEFT_ARROW_KEY
extern int g_0x007cdc94; // best guess: INSERT_KEY
extern int g_0x007cdc98; // best guess: DELETE_KEY
extern int g_0x007cdd90; // best guess: ALT_LEFT_ARROW
extern int g_0x007cdd94; // best guess: ALT_RIGHT_ARROW
extern int g_0x007ce190; // best guess: g_chatCommandMode1
extern int g_0x007ce194; // best guess: g_chatCommandMode2
// 0x005257fa ProcessMovementKeys
#include "EQMisc.h"   // g_AlternateKeyMap
extern "C" int g_0x007cdc4c[];

int ExecuteCmd(int nCmd, int Down, int keyId);   // ExecuteCmd -- the definer's C++ declaration (was extern "C" void __cdecl (int cmd, int a, int b)) // 0x0054050c

int __cdecl ProcessMovementKeys(int keyCode, int charCode)   // 0x005257fa
{
    int one = 1;
    int zero = 0;
    unsigned int masked = keyCode & 0xd00000ff;
    if (masked == (unsigned int)g_0x007cd860 || masked == (unsigned int)g_0x007cdc60) {
        ExecuteCmd(5, one, zero);   // 0x0054050c
    }
    if (masked == (unsigned int)g_0x007cd864 || masked == (unsigned int)g_0x007cdc64) {
        ExecuteCmd(6, one, zero);   // 0x0054050c
    }
    if (masked == (unsigned int)g_0x007cd85c || masked == (unsigned int)g_0x007cdc5c) {
        ExecuteCmd(4, one, zero);   // 0x0054050c
    }
    if (masked == (unsigned int)g_0x007cd858 || masked == (unsigned int)g_0x007cdc58) {
        ExecuteCmd(3, one, zero);   // 0x0054050c
    }
    unsigned int alt = keyCode & 0xb00000ff;
    if (alt == (unsigned int)g_0x007cd894 || alt == (unsigned int)g_0x007cdc94) {
        ExecuteCmd(0x12, one, zero);   // 0x0054050c
    }
    if (alt == (unsigned int)g_0x007cd898 || alt == (unsigned int)g_0x007cdc98) {
        ExecuteCmd(0x13, one, zero);   // 0x0054050c
    }
    g_0x007ce190 = zero;
    g_0x007ce194 = zero;
    if (keyCode == g_0x007cd990 || keyCode == g_0x007cdd90) {
        g_0x007ce190 = one;
    }
    else if (keyCode == g_0x007cd994 || keyCode == g_0x007cdd94) {
        g_0x007ce194 = one;
    }
    else {
        int* p = g_AlternateKeyMap;   // 0x007cdc4c
        int i = zero;
        do {
            if (keyCode == p[-0x100] || keyCode == *p) {
                ExecuteCmd(i, one, zero);   // 0x0054050c
                charCode = -1;
            }
            p++;
            i++;
        } while ((int)p <= (int)(g_AlternateKeyMap + 130));   // 0x007cde54
    }
    return charCode;
}
