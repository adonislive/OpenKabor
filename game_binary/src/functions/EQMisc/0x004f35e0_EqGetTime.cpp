#include "EQMisc.h"

// 0x004f35e0
int EqGetTime() {
    return (int)EqGetTime64();   // 0x004f35c7
}
