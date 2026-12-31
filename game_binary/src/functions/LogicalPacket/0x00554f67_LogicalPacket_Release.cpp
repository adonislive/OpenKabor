// 0x00554f67 UdpLibrary::LogicalPacket::Release (label was NetworkConnection_DecrementRefCount)
// DEC [ECX+4]; JNZ; TEST ECX,ECX; JZ; MOV EAX,[ECX]; PUSH 1; CALL [EAX+0x18]; RET -- `delete this` through the virtual
// dtor in slot 6. UDP: was the extern "C" __fastcall g_0x00554f67 on a local stub; slot 1 of the
// LogicalPacket vtables; 2003: if (--mRefCount == 0) delete this;
#include "LogicalPacket.h"

// 0x00554f67
void UdpLibrary::LogicalPacket::Release() const
{
    if (--mRefCount == 0)
        delete (LogicalPacket*)this;
}

