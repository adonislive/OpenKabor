// 0x00553f79 UdpConnection::EncryptXorBuffer
// keyData assigned first (-> EBX), outputBuffer param
// reused as the running prev value (-> spilled to [ebp+8] home slot).
#include "UdpManager.h"   // UdpLibrary (UDP)
#include "UdpConnection.h"   // UdpLibrary (UDP)
#include "UdpReliableChannel.h"   // UdpLibrary (UDP)

#pragma optimize("y", off)
// 0x00553f79
int UdpLibrary::UdpConnection::EncryptXorBuffer(unsigned char* outputBuffer, const unsigned char* inputBuffer, int length)
{
    unsigned int* currentInput;
    unsigned int* keyData;
    unsigned int* currentOutput;

    unsigned int* end;

    keyData = (unsigned int*)mEncryptXorBuffer;
    currentInput = (unsigned int*)inputBuffer;
    currentOutput = (unsigned int*)outputBuffer;
    end = (unsigned int*)(length + (int)inputBuffer);
    outputBuffer = (unsigned char*)mEncryptCode;   // the running value starts at the encrypt code

    volatile unsigned int* prevSlot = (volatile unsigned int*)&outputBuffer;
    for (;;) {
        if (currentInput + 1 > end) break;
        unsigned int v = *currentInput;
        currentInput = currentInput + 1;
        unsigned int r = v ^ *prevSlot ^ *keyData;
        *currentOutput = r;
        currentOutput = currentOutput + 1;
        *prevSlot = r;
        keyData = keyData + 1;
    }
    while (currentInput != end) {
        *(unsigned char*)currentOutput = *(unsigned char*)currentInput ^ *(unsigned char*)keyData;
        currentOutput = (unsigned int*)((int)currentOutput + 1);
        currentInput = (unsigned int*)((int)currentInput + 1);
        keyData = (unsigned int*)((int)keyData + 1);
    }
    return length;
}
#pragma optimize("", on)
