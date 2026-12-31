// 0x00553fcf UdpConnection::DecryptXorBuffer
// The tail loop's KEY byte is
//   read through a volatile pointer. for a commutative op with
//   two memory operands c2 picks the register operand by NODE WEIGHT (source order, named
//   temps, decl order and pointer typing are all ZERO-effect);
//   a volatile load cannot be folded into the memory operand, so it is forced into the
//   register first. Original: 8a 07 = mov al,[edi] (key) / 32 02 = xor al,[edx] (input).
#include "UdpManager.h"   // UdpLibrary (UDP)
#include "UdpConnection.h"   // UdpLibrary (UDP)
#include "UdpReliableChannel.h"   // UdpLibrary (UDP)

#pragma optimize("y", off)
// 0x00553fcf
int UdpLibrary::UdpConnection::DecryptXorBuffer(unsigned char* outputBuffer, const unsigned char* inputBuffer, int dataLength)
{
    unsigned int* currentInput;
    unsigned int* keyData;
    unsigned int* end;
    unsigned int* currentOutput;
    unsigned int prev;

    currentInput = (unsigned int*)inputBuffer;
    currentOutput = (unsigned int*)outputBuffer;
    end = (unsigned int*)((int)inputBuffer + dataLength);
    prev = mEncryptCode;
    keyData = (unsigned int*)mEncryptXorBuffer;

    for (;;) {
        if (currentInput + 1 > end) break;
        unsigned int v = *currentInput;
        unsigned int r = *keyData ^ v ^ prev;
        *currentOutput = r;
        currentOutput = currentOutput + 1;
        prev = v;
        currentInput = currentInput + 1;
        keyData = keyData + 1;
    }
    while (currentInput != end) {
        *(unsigned char*)currentOutput = *(volatile unsigned char*)keyData ^ *(unsigned char*)currentInput;
        currentInput = (unsigned int*)((int)currentInput + 1);
        currentOutput = (unsigned int*)((int)currentOutput + 1);
        keyData = (unsigned int*)((int)keyData + 1);
    }
    return dataLength;
}
#pragma optimize("", on)
