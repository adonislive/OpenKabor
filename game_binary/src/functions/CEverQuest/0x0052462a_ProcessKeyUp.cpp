#include "EQ_CharSelS.h"
#include "dinput.h"   // the DIK_ scan codes
extern int g_0x00799738; // best guess: KeyMods
extern int g_0x0079973c; // best guess: CTRLisPressed
extern int g_0x00799740; // best guess: ALTisPressed
extern int g_0x007cd858; // best guess: STRAFE_LEFT_KEY
extern int g_0x007cd85c; // best guess: STRAFE_RIGHT_KEY
extern int g_0x007cd860; // best guess: TURN_RIGHT_KEY
extern int g_0x007cd864; // best guess: TURN_LEFT_KEY
extern int g_0x007cd894; // best guess: GUILD_WINDOW_KEY
extern int g_0x007cd898; // best guess: OPTIONS_WINDOW_KEY
extern int g_0x007cda08; // best guess: SHIFT_STRAFE_LEFT_KEY
extern int g_0x007cda0c; // best guess: SHIFT_STRAFE_RIGHT_KEY
extern int g_0x007cda10; // best guess: SHIFT_TURN_RIGHT_KEY
extern int g_0x007cda14; // best guess: SHIFT_TURN_LEFT_KEY
extern int g_0x007cda18; // best guess: SHIFT_INVENTORY_KEY
extern int g_0x007cda1c; // best guess: SHIFT_QUEST_LOG_KEY
extern int g_0x007cdc58; // best guess: UP_ARROW_KEY
extern int g_0x007cdc5c; // best guess: DOWN_ARROW_KEY
extern int g_0x007cdc60; // best guess: RIGHT_ARROW_KEY
extern int g_0x007cdc64; // best guess: LEFT_ARROW_KEY
extern int g_0x007cdc94; // best guess: INSERT_KEY
extern int g_0x007cdc98; // best guess: DELETE_KEY
extern int g_0x007cde08; // best guess: SHIFT_UP_ARROW_KEY
extern int g_0x007cde0c; // best guess: SHIFT_DOWN_ARROW_KEY
extern int g_0x007cde10; // best guess: SHIFT_RIGHT_ARROW_KEY
extern int g_0x007cde14; // best guess: SHIFT_LEFT_ARROW_KEY
extern int g_0x007cde18; // best guess: SHIFT_PAGE_UP_KEY
extern int g_0x007cde1c; // best guess: SHIFT_PAGE_DOWN_KEY
extern int g_0x007ce190; // best guess: g_chatCommandMode1
extern int g_0x007ce194; // best guess: g_chatCommandMode2
extern int g_0x007ce380; // best guess: BackspacePressed
extern int g_0x007cf294; // 0x007cf294: key repeat, the game time (ms) of the next repeat (UpdateKeyRepeat 0x005404d8)
extern int g_0x007cf298; // 0x007cf298: key repeat, the delay (ms) (UpdateKeyRepeat 0x005404d8)
// 0x0052462a ProcessKeyUp
// keyCode is changed in place (no copy), with a separate down-counter n.

#include "CEverQuest.h"


#include "EQMisc.h"   // g_AlternateKeyMap
extern "C" int g_0x007cdc4c[];

int ExecuteCmd(int nCmd, int Down, int keyId);   // ExecuteCmd -- the definer's C++ declaration (was extern "C" void __cdecl (int, int, int)) // 0x0054050c

#pragma optimize("y", off)

void __cdecl ProcessKeyUp(int keyCode)   // 0x0052462a
{
    int zero = 0;
    if (g_pCharSelS == (EQ_CharSelS*)zero) {
        g_0x007cf298 = zero;
        g_0x007cf294 = zero;
        g_0x007ce190 = zero;
        g_0x007ce194 = zero;
        if (g_0x00799738 != zero) keyCode |= 0x10000000;
        if (g_0x0079973c != zero) keyCode |= 0x20000000;
        if (g_0x00799740 != zero) keyCode |= 0x40000000;
        if ((char)keyCode == DIK_BACK &&
            (g_pEverQuest->TypingMode() == 2 || g_0x007ce380 != zero)) // 0x0054042d
            ExecuteCmd(0xcd, zero, zero);   // 0x0054050c
        if (((g_0x007cd860 ^ keyCode) & 0xff) == 0 || ((g_0x007cdc60 ^ keyCode) & 0xff) == 0) ExecuteCmd(5, zero, zero);   // 0x0054050c
        if (((g_0x007cd864 ^ keyCode) & 0xff) == 0 || ((g_0x007cdc64 ^ keyCode) & 0xff) == 0) ExecuteCmd(6, zero, zero);   // 0x0054050c
        if (((g_0x007cd85c ^ keyCode) & 0xff) == 0 || ((g_0x007cdc5c ^ keyCode) & 0xff) == 0) ExecuteCmd(4, zero, zero);   // 0x0054050c
        if (((g_0x007cd858 ^ keyCode) & 0xff) == 0 || ((g_0x007cdc58 ^ keyCode) & 0xff) == 0) ExecuteCmd(3, zero, zero);   // 0x0054050c
        if (((g_0x007cd894 ^ keyCode) & 0xff) == 0 || ((g_0x007cdc94 ^ keyCode) & 0xff) == 0) ExecuteCmd(0x12, zero, zero);   // 0x0054050c
        if (((g_0x007cd898 ^ keyCode) & 0xff) == 0 || ((g_0x007cdc98 ^ keyCode) & 0xff) == 0) ExecuteCmd(0x13, zero, zero);   // 0x0054050c
        if (((g_0x007cda10 ^ keyCode) & 0xff) == 0 || ((g_0x007cde10 ^ keyCode) & 0xff) == 0) ExecuteCmd(0x71, zero, zero);   // 0x0054050c
        if (((g_0x007cda14 ^ keyCode) & 0xff) == 0 || ((g_0x007cde14 ^ keyCode) & 0xff) == 0) ExecuteCmd(0x72, zero, zero);   // 0x0054050c
        if (((g_0x007cda0c ^ keyCode) & 0xff) == 0 || ((g_0x007cde0c ^ keyCode) & 0xff) == 0) ExecuteCmd(0x70, zero, zero);   // 0x0054050c
        if (((g_0x007cda08 ^ keyCode) & 0xff) == 0 || ((g_0x007cde08 ^ keyCode) & 0xff) == 0) ExecuteCmd(0x6f, zero, zero);   // 0x0054050c
        if (((g_0x007cda18 ^ keyCode) & 0xff) == 0 || ((g_0x007cde18 ^ keyCode) & 0xff) == 0) ExecuteCmd(0x73, zero, zero);   // 0x0054050c
        if (((g_0x007cda1c ^ keyCode) & 0xff) == 0 || ((g_0x007cde1c ^ keyCode) & 0xff) == 0) ExecuteCmd(0x74, zero, zero);   // 0x0054050c
        g_pEverQuest->TypingMode(); // 0x0054042d
        int* p = g_AlternateKeyMap;   // 0x007cdc4c
        int i = zero;
        int n = 0x83;
        do {
            if (keyCode == p[-0x100] || keyCode == p[0])
                ExecuteCmd(i, zero, zero);   // 0x0054050c
            i++;
            p++;
            n = n - 1;
        } while (n != 0);
    }
}
