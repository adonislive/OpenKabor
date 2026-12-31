#include "rdplib.h"

// 0x1003bae0 sleep_ms (the Mac client's name) -- waits for ms milliseconds
void __cdecl sleep_ms(unsigned int ms)
{
    Sleep(ms);
}
