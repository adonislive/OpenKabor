#include "UdpManager.h"   // UdpLibrary (UDP)
#include "UdpConnection.h"   // UdpLibrary (UDP)
#include "UdpReliableChannel.h"   // UdpLibrary (UDP)
#include "UdpMisc.h"

// 0x005539da UdpConnection::LastReceive

// 0x005539da
int UdpLibrary::UdpConnection::LastReceive() const
{
    __int64 stored = mLastReceiveTime;
    __int64 elapsed = UdpLibrary::UdpMisc::Clock() - stored;
    if (elapsed > 2000000000i64)
        return 2000000000;
    return (unsigned int)elapsed;
}
