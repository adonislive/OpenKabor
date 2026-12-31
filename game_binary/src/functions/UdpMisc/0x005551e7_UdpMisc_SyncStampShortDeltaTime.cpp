#include "UdpMisc.h"   // UdpLibrary::UdpMisc (UDP)

// 0x005551e7 UdpMisc::SyncStampShortDeltaTime (Mac, PPC, 2003; our earlier name calculateSequenceDifference)
int UdpLibrary::UdpMisc::SyncStampShortDeltaTime(unsigned short current, unsigned short previous) { unsigned short diff = (unsigned short)(current - previous); if (diff > 0x7fff) { return 0xffff - diff; } return diff; }
