#include "UdpManager.h"   // UdpLibrary (UDP)
#include "UdpConnection.h"   // UdpLibrary (UDP)
#include "UdpReliableChannel.h"   // UdpLibrary (UDP)
// 0x00551f93 UdpManager::ProcessRawPacket (Mac, 2003; our earlier name processNetworkPackets)
// member fn, ECX=this=EBX, RET 4, SEH __EH_prolog cookie 0x5db642 (from the new UdpConnection's throw-cleanup)

// 0x00551f93
void UdpLibrary::UdpManager::ProcessRawPacket(const UdpLibrary::UdpManager::PacketHistoryEntry* pkt)
{
    unsigned char* hdr = pkt->mBuffer;
    if (hdr[0] == 0 && hdr[1] == 0x1c)   // port alive: ignored
        return;

    UdpConnection* conn = AddressGetConnection(pkt->mIp, pkt->mPort);   // 0x0055209d
    if (conn == 0) {
        hdr = pkt->mBuffer;
        unsigned char op = hdr[0];
        if (op == 0 && hdr[1] == 1 && pkt->mLen == 0xe) {   // a connect request
            if (mConnectionListCount < mParams.maxConnections) {
                unsigned int val = ((unsigned int)hdr[2] << 8) | hdr[3];
                val = (val << 8) | hdr[4];
                val = (val << 8) | hdr[5];
                if (val == 2 && (void*)mParams.handler != (void*)conn) {   // protocol version 2, and a handler to accept it
                    UdpConnection* obj = new UdpLibrary::UdpConnection(this, pkt);
                    mParams.handler->OnConnectRequest(obj);
                    obj->Release(); // 0x0049cc96
                }
            }
        } else {
            if (mParams.replyUnreachableConnection != 0) {
                if (op != 0 || (hdr[1] != 0x1d && hdr[1] != 5)) {
                    unsigned char buf[8];
                    buf[0] = 0;
                    buf[1] = 0x1d;   // unreachable connection
                    ActualSend(buf, 2, pkt->mIp, pkt->mPort);   // 0x00551ddc
                }
            }
        }
    } else {
        conn->mRefCount++;
        conn->ProcessRawPacket(pkt); // 0x005528ca
        conn->Release(); // 0x0049cc96
    }
}
