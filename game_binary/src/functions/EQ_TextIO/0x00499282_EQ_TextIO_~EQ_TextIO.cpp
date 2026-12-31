// COMPILE_FLAGS: /O1


#include <stdlib.h>  // free (the real C runtime header)
extern "C" void* g_0x00809444;
extern "C" void* g_0x00809448;
extern "C" void* g_0x0080944c;
extern "C" void* g_0x00809450;
extern "C" void* g_0x00809454;
extern "C" void* g_0x00809458;

#include "EQ_TextIO.h"

// 0x00499282 EQ_TextIO::~EQ_TextIO
EQ_TextIO::~EQ_TextIO()
{
    DelButtons();
    if (g_0x00809444) { free(g_0x00809444); g_0x00809444 = 0; }  // 0x005c7bed
    if (g_0x00809448) { free(g_0x00809448); g_0x00809448 = 0; }  // 0x005c7bed
    if (g_0x0080944c) { free(g_0x0080944c); g_0x0080944c = 0; }  // 0x005c7bed
    if (g_0x00809450) { free(g_0x00809450); g_0x00809450 = 0; }  // 0x005c7bed
    if (g_0x00809454) { free(g_0x00809454); g_0x00809454 = 0; }  // 0x005c7bed
    if (g_0x00809458) { free(g_0x00809458); g_0x00809458 = 0; }  // 0x005c7bed
}
