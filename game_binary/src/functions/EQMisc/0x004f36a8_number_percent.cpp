#include "EQMisc.h"

// 0x004f36a8 number_percent
int number_percent() {   // 0x004f36a8 (was g_0x004f36a8, now the Mac / PPC name)
    return RandNbr() % 100 + 1; }
