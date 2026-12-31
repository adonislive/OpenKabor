// UdpConnectionHandler.h -- shared class header. UdpLibrary::UdpConnectionHandler.
// data close-out: the connection-handler interface of the UdpLibrary release, which
// ChannelServerApi derives from (Mac: typeinfo for UdpLibrary::UdpConnectionHandler / ChannelServerApi). Source: the
// 2003 UdpHandler.hpp class with the two later changes UdpLibraryRelease.txt dates:
// "moved user-supplied encryption callbacks from the UdpConnectionHandler to the UdpManagerHandler" (so they
// are here; their order is 2003 UdpManagerHandler's -- eqgame folds all four to one body, so the order is not visible)
// and "made API and library more const safe" (which parameters is not recorded; OnRoutePacket's and OnCrcReject's data and the four user-supplied callbacks' sourceData are const here, as in 2003 UdpHandler.hpp); added
// OnPacketCorrupt (not here). 8 slots = ChannelServerApi's vtable 0x005e79e4. The defaults are identical-code folds in
// eqgame: 0x004d0565 (ret 4), 0x0054f16d (ret 0Ch), 0x005511c6 (memcpy, return the length). The binary holds no vtable
// of this class itself.
#ifndef UDPCONNECTIONHANDLER_H
#define UDPCONNECTIONHANDLER_H

namespace UdpLibrary {

class UdpConnection;

class UdpConnectionHandler {
public:
    virtual void OnRoutePacket(UdpConnection* con, const unsigned char* data, int dataLen) = 0;                               // slot 0
    virtual void OnConnectComplete(UdpConnection* con);                                                                      // slot 1, 0x004d0565 (fold)
    virtual void OnTerminated(UdpConnection* con);                                                                           // slot 2, 0x004d0565 (fold)
    virtual void OnCrcReject(UdpConnection* con, const unsigned char* data, int dataLen);                                    // slot 3, 0x0054f16d (fold)
    virtual int OnUserSuppliedEncrypt(UdpConnection* con, unsigned char* destData, const unsigned char* sourceData, int sourceLen);   // slot 4, 0x005511c6
    virtual int OnUserSuppliedDecrypt(UdpConnection* con, unsigned char* destData, const unsigned char* sourceData, int sourceLen);   // slot 5, 0x005511c6 (fold)
    virtual int OnUserSuppliedEncrypt2(UdpConnection* con, unsigned char* destData, const unsigned char* sourceData, int sourceLen);  // slot 6, 0x005511c6 (fold)
    virtual int OnUserSuppliedDecrypt2(UdpConnection* con, unsigned char* destData, const unsigned char* sourceData, int sourceLen);  // slot 7, 0x005511c6 (fold)
};

}   // namespace UdpLibrary

#endif // UDPCONNECTIONHANDLER_H
