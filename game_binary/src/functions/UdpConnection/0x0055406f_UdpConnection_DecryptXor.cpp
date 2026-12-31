// 0x0055406f UdpConnection::DecryptXor
// member function (ECX=this). Streaming XOR decode, sibling of DecryptXorBuffer (0x00553fcf).
// Rolling key starts at mEncryptCode; each 4-byte word: out = in ^ key, key = in.
// Then trailing bytes XOR the key low byte. Returns the length argument.
#include "UdpManager.h"   // UdpLibrary (UDP)
#include "UdpConnection.h"   // UdpLibrary (UDP)
#include "UdpReliableChannel.h"   // UdpLibrary (UDP)

// 0x0055406f
int UdpLibrary::UdpConnection::DecryptXor(unsigned char* outputBuffer, const unsigned char* inputBuffer, int length)
{
    const unsigned char* currentInput;
    unsigned char* currentOutput;
    const unsigned char* end;
    int key;

    currentInput = inputBuffer;
    currentOutput = outputBuffer;
    end = inputBuffer + length;
    key = mEncryptCode;

    for (;;) {
        if (currentInput + 4 > end) break;
        int v = *(const int*)currentInput;
        *(int*)currentOutput = v ^ key;
        key = v;
        currentInput = currentInput + 4;
        currentOutput = currentOutput + 4;
    }
    while (currentInput != end) {
        *currentOutput = *currentInput++ ^ (unsigned char)key;
        currentOutput++;
    }
    return length;
}
