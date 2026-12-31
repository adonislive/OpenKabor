// COMPILE_FLAGS: /O2
// Login: a variable with a value.
#include "Login.h"

int loginScreen = -1;                   // 0x10058650 (our name): the login screen that is open: SCREEN_LOGIN, SCREEN_PIN_CHANGE or SCREEN_NEXT_CODE, else -1
