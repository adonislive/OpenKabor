#include "UdpManager.h"   // UdpLibrary (UDP)
#include "UdpConnection.h"   // UdpLibrary (UDP)
#include "UdpReliableChannel.h"   // UdpLibrary (UDP)

// 0x00553eca UdpConnection::EncryptNone (and DecryptNone, the same code, defined below)
// Thunk: re-pushes 3 params to cdecl callee, returns sourceLen
// PUSH [ESP+C]; PUSH [ESP+C]; PUSH [ESP+C]; CALL cdecl; MOV EAX,[ESP+18]; ADD ESP,C; RET C

extern "C" void* memcpy(void*, const void*, unsigned int);

// 0x00553eca
int UdpLibrary::UdpConnection::EncryptNone(unsigned char* destData, const unsigned char* sourceData, int sourceLen)
{
    memcpy(destData, sourceData, sourceLen); // 0x005c6c50
    return sourceLen;
}

// 0x00553eca (also: DecryptNone -- the 2003 source's DecryptNone is the same code as EncryptNone and eqgame keeps one
// copy; SetupEncryptModel stores both; the decided form for identical-code folds: both defined here, the first carries the marker)
int UdpLibrary::UdpConnection::DecryptNone(unsigned char* destData, const unsigned char* sourceData, int sourceLen)
{
    memcpy(destData, sourceData, sourceLen); // 0x005c6c50
    return sourceLen;
}
