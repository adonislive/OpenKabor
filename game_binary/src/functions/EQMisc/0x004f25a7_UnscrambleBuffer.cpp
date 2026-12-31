#include "EQMisc.h"   // g_SessionKey
// 0x004f25a7 UnscrambleBuffer
// Mac (__Z16UnscrambleBufferPvi) and PPC (UnscrambleBuffer__FPvi) name it as our code does; the label said decryptNetworkBuffer.


extern "C" int __cdecl UnscrambleBuffer(void* data, int size)   // 0x004f25a7; (void*, int) as Mac and PPC give it
{
    unsigned int* buffer = (unsigned int*)data;
    unsigned int bufferSize = size;
    unsigned int* p = buffer;
    int blocks = (int)(bufferSize >> 3);
    unsigned __int64 keyAcc = g_SessionKey;

    if (blocks > 0) {
        int counter = blocks;
        do {
            unsigned __int64 sum = *(unsigned __int64*)p + keyAcc;
            unsigned __int64 v = ((sum >> 14) | (sum << 50)) - 0x659365e7;
            unsigned __int64 newBuf = (v << 35) | (v >> 29);
            keyAcc += newBuf - 0x659365e7;
            *(unsigned __int64*)p = newBuf;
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
