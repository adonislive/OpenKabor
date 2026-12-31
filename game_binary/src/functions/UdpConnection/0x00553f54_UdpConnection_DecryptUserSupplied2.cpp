#include "UdpManager.h"   // UdpLibrary (UDP)
#include "UdpConnection.h"   // UdpLibrary (UDP)
#include "UdpReliableChannel.h"   // UdpLibrary (UDP)
#include "UdpConnectionHandler.h"

// 0x00553f54 UdpConnection::DecryptUserSupplied2
// member function, 3 stack params (RET 0xC): the connection handler's OnUserSuppliedDecrypt2 (slot 7), when there is a handler

// 0x00553f54
int UdpLibrary::UdpConnection::DecryptUserSupplied2(unsigned char* destData, const unsigned char* sourceData, int sourceLen)
{
    UdpConnectionHandler* h = mHandler;
    if (h)
        return h->OnUserSuppliedDecrypt2(this, destData, sourceData, sourceLen);   // 0x005511c6
    return 0;
}
