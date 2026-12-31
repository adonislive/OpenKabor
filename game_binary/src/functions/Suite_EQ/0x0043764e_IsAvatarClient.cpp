// 0x0043764e IsAvatarClient
// Mac (__Z14IsAvatarClientv) and PPC (IsAvatarClient__Fv) name it as our code does; the file was ReturnsZeroOrFalse.
// It returns 0. One of the Suite_EQ module's free functions; the fold below is defined in this file with it.
char __cdecl IsAvatarClient(void)   // 0x0043764e
{
    return 0;
}

// the same address, folded (UDP): slot 5 of the seven LogicalPacket-family vtables points here
// UdpLibrary::LogicalPacket::IsInternalPacket (2003: virtual bool IsInternalPacket() const { return false; }) is the same
// code; eqgame keeps one copy for game code and library (identical-code folding at the link).
#include "LogicalPacket.h"

bool UdpLibrary::LogicalPacket::IsInternalPacket() const
{
    return false;
}
