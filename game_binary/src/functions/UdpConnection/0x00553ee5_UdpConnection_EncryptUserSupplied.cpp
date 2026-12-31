#include "UdpManager.h"   // UdpLibrary (UDP)
#include "UdpConnection.h"   // UdpLibrary (UDP)
#include "UdpReliableChannel.h"   // UdpLibrary (UDP)
#include "UdpConnectionHandler.h"

// 0x00553ee5 UdpConnection::EncryptUserSupplied
// member function, 3 stack params (RET 0xC): the connection handler's OnUserSuppliedEncrypt (slot 4), when there is a handler

// 0x00553ee5
int UdpLibrary::UdpConnection::EncryptUserSupplied(unsigned char* destData, const unsigned char* sourceData, int sourceLen)
{
    UdpConnectionHandler* h = mHandler;
    if (h)
        return h->OnUserSuppliedEncrypt(this, destData, sourceData, sourceLen);   // 0x005511c6
    return 0;
}
