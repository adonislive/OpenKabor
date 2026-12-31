#include "UdpManager.h"   // UdpLibrary (UDP)
#include "UdpConnection.h"   // UdpLibrary (UDP)
#include "UdpReliableChannel.h"   // UdpLibrary (UDP)
#include <string.h>  // memset (the real C runtime header)
#include <stdlib.h>  // abs (the real C runtime header)
#include "UdpMisc.h"
// 0x00553ae1 UdpConnection::ExpireSendBin
// Returns abs(time / 25), the current bin; clears the bins passed since mLastSendBin and takes them off mOutgoingBytesLastSecond.

#pragma optimize("y", off)
// 0x00553ae1
int UdpLibrary::UdpConnection::ExpireSendBin()
{
    int slot = abs((int)(UdpLibrary::UdpMisc::Clock() / 0x19));  // 0x005c7180
    int diff = slot - mLastSendBin;
    if (diff > 0x28) {
        memset(mSendBin, 0, 0xa0);  // 0x005c6810
        mOutgoingBytesLastSecond = 0;
    } else if (diff > 0) {
        for (int i = 0; i < diff; i++) {
            int idx = (slot + i) % 0x28;
            mOutgoingBytesLastSecond -= mSendBin[idx];
            mSendBin[idx] = 0;
        }
    }
    return slot;
}
#pragma optimize("", on)
