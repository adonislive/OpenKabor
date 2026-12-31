#include "UdpConnection.h"   // UdpLibrary (UDP)
#include "UdpReliableChannel.h"   // UdpLibrary (UDP)
#include <string.h>  // memset (the real C runtime header)
#include "UdpMisc.h"

// 0x00551baa UdpManager::ResetStats (2003; our earlier name NetworkConnection_InitializeNetworkBuffers)
#include "UdpManager.h"
// 0x00551baa
void UdpLibrary::UdpManager::ResetStats()
{
    mManagerStatsResetTime = UdpLibrary::UdpMisc::Clock();   // 0x00555184
    memset(&mBytesSent, 0, (char*)&mManagerStatsResetTime - (char*)&mBytesSent);   // the statistics, mBytesSent to Unknown1F8 (0x88 bytes)
}
