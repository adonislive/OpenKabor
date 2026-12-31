#include "UdpConnection.h"   // UdpLibrary (UDP)
#include "UdpReliableChannel.h"   // UdpLibrary (UDP)
#include "UdpMisc.h"
#include "UdpManager.h"
#include "UdpConnectionHandler.h"
// 0x005524e1 UdpConnection::InternalDisconnect (Mac, 2003; our earlier name closeUdpConnection)
// member function, this=ESI, /Os, RET 12

// 0x005524e1
void UdpLibrary::UdpConnection::InternalDisconnect(int flushTimeout, char notify, DisconnectReason reason)
{
    char packet[256];
    int status = mStatus;
    mDisconnectReason = reason;
    UdpManager* udpManager = mUdpManager;

    if (udpManager != 0) {
        if (flushTimeout > 0) {   // flush first: disconnect pending until mDisconnectFlushTimeout
            FlushMultiBuffer();
            __int64 ts = UdpLibrary::UdpMisc::Clock();
            mDisconnectFlushStamp = ts;
            mDisconnectFlushTimeout = flushTimeout;
            ScheduleTimeNow();
            if (mStatus == 3) return;
            mStatus = 3;
            mUdpManager->KeepUntilDisconnected(this);
            return;
        }
        if (status == 1 || status == 3) {   // tell the other side: packet type 5, terminate
            packet[0] = 0;
            packet[1] = 5;
            UdpLibrary::UdpMisc::PutValue32(packet + 2, mConnectCode);   // 0x005525be
            PhysicalSend((unsigned char*)(packet), 6);
        }
        mUdpManager->RemoveConnection(this); // 0x005517f9
        mUdpManager = 0;
    }

    mStatus = 2;
    if (status == 1 && udpManager != 0 && notify != 0) {
        UdpConnectionHandler* cb = mHandler;
        if (cb) cb->OnTerminated(this);
    }
}
