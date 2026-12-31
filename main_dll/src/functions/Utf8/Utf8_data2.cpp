// COMPILE_FLAGS: /O2
// Utf8: variables with values.
#include "Utf8.h"

int g_0x10059084 = 1;                                    // 0x10059084: no code uses it
char UTF8_charSizeArray[16] = {                          // 0x10059088 (the Mac client's name): how many bytes a character has, by bits 2 to 5 of its first byte
      2,   2,   2,   2,   2,   2,   2,   2,   3,   3,   3,   3,   4,   4,   5,   6
};
