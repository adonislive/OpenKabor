#include "EQMisc.h"   // g_SessionKey


extern "C" int __cdecl UnscrambleBuffer2(void* data, int size)   // 0x004f2672; (void*, int) as Mac and PPC give it
{
    unsigned int* buffer = (unsigned int*)data;
    unsigned int bufferSize = size;
    unsigned int* p = buffer;
    int blocks = (int)(bufferSize >> 3);
    unsigned __int64 keyAcc = g_SessionKey + 0x659365e7;

    if (blocks > 0) {
        int counter = blocks;
        do {
            unsigned __int64 sum = *(unsigned __int64*)p + keyAcc;
            unsigned __int64 r1 = ((sum >> 7) | (sum << 57)) - 0x422437a9;
            unsigned __int64 r2 = (r1 << 25) | (r1 >> 39);
            keyAcc += r2 - 0x422437a9;
            *(unsigned __int64*)p = r2;
            p += 2;
            counter--;
        } while (counter != 0);
    }

    unsigned __int64 saved = *(unsigned __int64*)buffer;
    int mid = blocks / 2;
    unsigned int* midPtr = buffer + mid * 2;
    buffer[0] = midPtr[0];
    buffer[1] = midPtr[1];
    midPtr[0] = (unsigned int)saved;
    midPtr[1] = (unsigned int)(saved >> 32);
    return 1;
}
