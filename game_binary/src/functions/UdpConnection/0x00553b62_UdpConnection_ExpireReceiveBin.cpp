#include "UdpManager.h"   // UdpLibrary (UDP)
#include "UdpConnection.h"   // UdpLibrary (UDP)
#include "UdpReliableChannel.h"   // UdpLibrary (UDP)
#include <string.h>  // memset (the real C runtime header)
#include <stdlib.h>  // abs (the real C runtime header)
#include "UdpMisc.h"
// 0x00553b62 UdpConnection::ExpireReceiveBin
// Returns abs(time / 25), the current bin; clears the bins passed since mLastReceiveBin and takes them off mIncomingBytesLastSecond.

#pragma optimize("y", off)
// 0x00553b62
int UdpLibrary::UdpConnection::ExpireReceiveBin()
{
    int slot = abs((int)(UdpLibrary::UdpMisc::Clock() / 0x19));  // 0x005c7180
    int diff = slot - mLastReceiveBin;
    if (diff > 0x28) {
        memset(mReceiveBin, 0, 0xa0);  // 0x005c6810
        mIncomingBytesLastSecond = 0;
    } else if (diff > 0) {
        for (int i = 0; i < diff; i++) {
            int idx = (slot + i) % 0x28;
            mIncomingBytesLastSecond -= mReceiveBin[idx];
            mReceiveBin[idx] = 0;
        }
    }
    return slot;
}
#pragma optimize("", on)
