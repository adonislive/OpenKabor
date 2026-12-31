#include "UdpManager.h"   // UdpLibrary (UDP)
#include "UdpConnection.h"   // UdpLibrary (UDP)
#include "UdpReliableChannel.h"   // UdpLibrary (UDP)
// 0x005541bc UdpConnection::GetChannelStatus
// member function, ECX=this, 2 stack params (channel, channelStatus), RET 8

extern "C" void* __cdecl memset(void*, int, unsigned int);



// 0x005541bc
void UdpLibrary::UdpConnection::GetChannelStatus(UdpChannel channel, ChannelStatus* channelStatus) const
{
    memset(channelStatus, 0, 0x30);
    if (channel >= 4 && channel <= 7) {
        UdpReliableChannel* ptr = mChannel[channel - 4];   // channels 4..7 are the reliable ones
        if (ptr != 0) {
            ptr->GetChannelStatus(channelStatus);
        }
    }
}
