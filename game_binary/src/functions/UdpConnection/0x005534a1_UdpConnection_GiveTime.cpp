// 0x005534a1 UdpConnection::GiveTime
#include "UdpManager.h"   // UdpLibrary (UDP)
#include "UdpConnection.h"   // UdpLibrary (UDP)
#include "UdpReliableChannel.h"   // UdpLibrary (UDP)
// 0x005534a1
void UdpLibrary::UdpConnection::GiveTime()
{
    UdpManager* cn = mUdpManager;
    if (cn) {
        cn->mRefCount++;
        char* flag = &mGettingTime;
        *flag = 1;
        this->InternalGiveTime();   // 0x005534cb
        *flag = 0;
        cn->Release();   // 0x0049cb15
    }
}
