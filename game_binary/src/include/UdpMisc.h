// UdpMisc.h -- shared class header. UdpLibrary::UdpMisc: the library's static helpers.
// UDP: in namespace UdpLibrary (#44 decision; Mac / PPC symbols UdpLibrary::UdpMisc::...),
// one static per eqgame function, named by body correspondence with the 2003 UdpLibrary source and the Mac symbols
//. PutValue32, the 24- and 64-bit Get / PutValue and CreateQuickLogicalPacket have the 2003
// types (passes 65 and 66); the others keep the definers' own. GetValue32 0x0049eb21 is an out-of-line copy of
// the 2003 inline, emitted in the game's network code. CreateQuickLogicalPacket 0x0055533e is declared here too.
#ifndef UDPMISC_H
#define UDPMISC_H

#include "CXStr.h"
#include "CXRect.h"

namespace UdpLibrary {

class LogicalPacket;

class UdpMisc {
public:
    typedef __int64 ClockStamp;

    static ClockStamp Clock();                                                     // 0x00555184 (2003 UdpLibrary.hpp: static ClockStamp Clock())
    static unsigned int GetValue32(unsigned char* buffer);                         // 0x0049eb21
    static int PutValue32(void* buffer, unsigned int value);                      // 0x005525be (2003 UdpLibrary.hpp: void* buffer)
    static unsigned int GetValue24(const void* buffer);                            // 0x00552ad4 (2003 UdpLibrary.hpp: uint, const void* buffer)
    static int PutValue64(void* buffer, __int64 value);                           // 0x00553339 (2003 UdpLibrary.hpp: void* buffer)
    static __int64 GetValue64(const void* buffer);                                 // 0x005533b6 (2003 UdpLibrary.hpp: udp_int64, const void* buffer)
    static int PutValue24(void* buffer, unsigned int value);                      // 0x00553d1b (2003 UdpLibrary.hpp: void* buffer)
    static int SyncStampShortDeltaTime(unsigned short stamp1, unsigned short stamp2);   // 0x005551e7 (Mac: ...23SyncStampShortDeltaTimeEtt)
    static int Random(int* seed);                                                  // 0x00555204
    static unsigned long Crc32(const void* buffer, int bufferLen, int encryptValue);   // 0x00555243 (2003 UdpLibrary.hpp: unsigned long, const void* buffer)
    static unsigned int GetVariableValue(const void* buffer, unsigned int* value); // 0x005552e4 (2003 UdpLibrary.hpp: uint, const void* buffer, uint* value)
    static LogicalPacket* CreateQuickLogicalPacket(const void* data, int dataLen, const void* data2, int dataLen2);   // 0x0055533e (2003 UdpLibrary.hpp: const void* data, data2)
};

}   // namespace UdpLibrary

#endif // UDPMISC_H