// COMPILE_FLAGS: /O2
// DllMain: variables with values.
#include "DllMain.h"
#include "Account.h"

int g_0x10058778 = 1;                       // 0x10058778: no code uses it, so nothing says what it is
short screenAfterLogin = SCREEN_NEWS_CHECK; // 0x1005877c (our name): the screen to go to after signing in, SCREEN_...
short returnScreen = SCREEN_START_MENU;     // 0x1005877e (our name): the screen that help, news, vote and the expansions go back to, SCREEN_...
int g_0x10058780 = 1;                       // 0x10058780: no code uses it, so nothing says what it is
bool useOwnWindow = true;                   // 0x10058784 (our name): make a window for the DLL at the start and destroy it at the end; nothing changes it
