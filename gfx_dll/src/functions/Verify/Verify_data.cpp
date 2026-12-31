// The zero-filled data of the Verify group, in the plain zero-filled section: it follows 0x10a4fac4 of PackFS_data. "= 0" makes the
// compiler write the variables in the order they stand here. The names with _ in front are those of the Mac client's verify.cpp.
#include "Verify.h"

extern "C" { VerifyStackEntry __vflStack[64] = {0}; }     // 0x10a4fac8
int g_0x10a4fcc8 = 0;                                     // 0x10a4fcc8  unused: nothing in the DLL reads or writes it; it fills the room between its neighbours
char _traceFile[512] = {0};                               // 0x10a4fccc
extern "C" { int __vflStackTop = 0; }                     // 0x10a4fecc
void (*_exitFunc)() = 0;                                  // 0x10a4fed0
