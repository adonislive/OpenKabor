#include "UdpManager.h"   // UdpLibrary (UDP)
#include "UdpConnection.h"   // UdpLibrary (UDP)
#include "UdpReliableChannel.h"   // UdpLibrary (UDP)
#include "UdpConnectionHandler.h"

// 0x00553f2f UdpConnection::EncryptUserSupplied2
// member function, 3 stack params (RET 0xC): the connection handler's OnUserSuppliedEncrypt2 (slot 6), when there is a handler

// 0x00553f2f
int UdpLibrary::UdpConnection::EncryptUserSupplied2(unsigned char* destData, const unsigned char* sourceData, int sourceLen)
{
    UdpConnectionHandler* h = mHandler;
    if (h)
        return h->OnUserSuppliedEncrypt2(this, destData, sourceData, sourceLen);   // 0x005511c6
    return 0;
}
