#include "UdpManager.h"   // UdpLibrary (UDP)
#include "UdpConnection.h"   // UdpLibrary (UDP)
#include "UdpReliableChannel.h"   // UdpLibrary (UDP)

// 0x0049cc96 UdpConnection_Release
// MMOBUGS's list (EQClasses.cpp:3059) names it as our code does; the label was ours,
// NetworkConnection_DecrementNetworkConnectionRefCount.
// 0x0049cc96
void UdpLibrary::UdpConnection::Release()
{
    if (--mRefCount == 0 && this) {
        this->~UdpConnection(); // 0x0055246d
        ::operator delete(this);  // 0x005c63b3
    }
}
