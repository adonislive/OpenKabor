#include "UdpManager.h"   // UdpLibrary (UDP)
#include "UdpConnection.h"   // UdpLibrary (UDP)
#include "UdpReliableChannel.h"   // UdpLibrary (UDP)
#include "UdpMisc.h"

// 0x00553a0b UdpConnection::ConnectionAge
// Twin of LastReceive 0x5539da on mConnectionCreateTime instead of mLastReceiveTime

// 0x00553a0b
int UdpLibrary::UdpConnection::ConnectionAge() const
{
    __int64 stored = mConnectionCreateTime;
    __int64 elapsed = UdpLibrary::UdpMisc::Clock() - stored;
    if (elapsed > 2000000000i64)
        return 2000000000;
    return (unsigned int)elapsed;
}
