#include "UdpReliableChannel.h"   // UdpLibrary (UDP)
#include <string.h>  // strcpy, strlen (the real C runtime header)
#include "UdpMisc.h"
#include "UdpConnection.h"


#include "ChannelServerApi.h"
#include "UdpManager.h"
// 0x0049ccb0 ChannelServerApi::GiveTime: sends the login once the connection is up, checks the reliable channel
// every 5 s (disconnect, reason 6, past 30 s unacked), then gives the manager its time
void ChannelServerApi::GiveTime()   // 0x0049ccb0
{
    char buffer[0x400];
    UdpLibrary::UdpConnection::ChannelStatus stat;

    if (mConnection && mConnection->mStatus == 1) {
        if (mLoginSent == 0) {
            buffer[1] = mLoginFlag;
            mLoginSent = 1;
            buffer[0] = 1;
            char* p = &buffer[2];
            strcpy(p, mUserName);  // 0x005c63c0
            p += strlen(mUserName) + 1;  // 0x005c69d0
            strcpy(p, mMailKey);  // 0x005c63c0
            p += strlen(mMailKey) + 1;  // 0x005c69d0
            mConnection->Send(UdpLibrary::cUdpChannelReliable1, buffer, (int)(p - buffer)); // 0x0055260a
        }

        __int64 last = mLastStatusCheckTime;
        __int64 elapsed = UdpLibrary::UdpMisc::Clock() - last;
        if (elapsed > 2000000000 || (int)elapsed > 5000) {
            mLastStatusCheckTime = UdpLibrary::UdpMisc::Clock();
            mConnection->GetChannelStatus(UdpLibrary::cUdpChannelReliable1, &stat); // 0x005541bc
            if (stat.oldestUnacknowledgedAge > 30000) {
                mConnection->InternalDisconnect(0, 0, UdpLibrary::UdpConnection::cDisconnectReasonApplication);   // 0x005524e1
            }
        }
    }
    mManager->GiveTime(0x32, true); // 0x005518d3
}
