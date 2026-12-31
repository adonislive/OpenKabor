
// 0x005511c6 UdpConnectionHandler::OnUserSuppliedEncrypt (2003; our earlier name memcpyThunk_5511c6)
// member function (this in ECX, unused), RET 0x10 (4 stack args), returns sourceLen; frameless
//
// Original disassembly:
//   005511c6: ff742410     push [esp+0x10]    ; count
//   005511ca: ff742410     push [esp+0x10]    ; src
//   005511ce: ff742410     push [esp+0x10]    ; dst
//   005511d2: e8795a0700   call memcpy
//   005511d7: 8b44241c     mov  eax, [esp+0x1c]  ; eax = count
//   005511db: 83c40c       add  esp, 0xc
//   005511de: c21000       ret  0x10
//
// data close-out: these are UdpLibrary::UdpConnectionHandler's default callbacks (the 2002
// release; UdpConnectionHandler.h), the four user-supplied encrypt / decrypt defaults folded by the linker into this one
// body, slots 4-7 of ChannelServerApi's vtable 0x005e79e4 (was ChannelServerApi::memcpyThunk_5511c6, named by no other
// file). The handler's other three defaults are defined here too, as in UdpLibrary.cpp: their eqgame bodies are folds
// at 0x004d0565 (ret 4) and 0x0054f16d (ret 0Ch) -- compiler_generated.txt `fold` lines with this file as producer.


#include <string.h>  // memcpy (the real C runtime header)
#include "UdpConnectionHandler.h"

namespace UdpLibrary {

int UdpConnectionHandler::OnUserSuppliedEncrypt(UdpConnection* con, unsigned char* destData, const unsigned char* sourceData, int sourceLen)   // 0x005511c6
{
    memcpy(destData, sourceData, sourceLen);  // 0x005c6c50
    return sourceLen;
}

int UdpConnectionHandler::OnUserSuppliedDecrypt(UdpConnection* con, unsigned char* destData, const unsigned char* sourceData, int sourceLen)   // fold of 0x005511c6
{
    memcpy(destData, sourceData, sourceLen);
    return sourceLen;
}

int UdpConnectionHandler::OnUserSuppliedEncrypt2(UdpConnection* con, unsigned char* destData, const unsigned char* sourceData, int sourceLen)   // fold of 0x005511c6
{
    memcpy(destData, sourceData, sourceLen);
    return sourceLen;
}

int UdpConnectionHandler::OnUserSuppliedDecrypt2(UdpConnection* con, unsigned char* destData, const unsigned char* sourceData, int sourceLen)   // fold of 0x005511c6
{
    memcpy(destData, sourceData, sourceLen);
    return sourceLen;
}

void UdpConnectionHandler::OnConnectComplete(UdpConnection* con)   // fold at 0x004d0565
{
}

void UdpConnectionHandler::OnTerminated(UdpConnection* con)   // fold at 0x004d0565
{
}

void UdpConnectionHandler::OnCrcReject(UdpConnection* con, const unsigned char* data, int dataLen)   // fold at 0x0054f16d
{
}

}   // namespace UdpLibrary
