#include "UdpManager.h"   // UdpLibrary (UDP)
#include "UdpConnection.h"   // UdpLibrary (UDP)
#include "UdpReliableChannel.h"   // UdpLibrary (UDP)
#include "HashTable.h"   // UdpLibrary::HashTable (UDP)
#include "PriorityQueue.h"   // UdpLibrary::PriorityQueue (UDP)
#include "PooledLogicalPacket.h"
// 0x005516a3 UdpManager::~UdpManager (Mac, 2003; our earlier name rdp_destroy_internal)
extern "C" void __stdcall closesocket(int);   // 0x0056cfae _closesocket@4 (library_names.h:152; WSOCK32 linker stub; this file's types kept)
extern "C" void __stdcall WSACleanup();   // 0x0056cfa8 _WSACleanup@0 (library_names.h:151; WSOCK32 linker stub; this file's types kept)

// 0x005516a3
UdpLibrary::UdpManager::~UdpManager()
{
    int zero = 0;

    PooledLogicalPacket* p1 = mPoolCreatedRoot;   // every pooled packet forgets this manager
    while (p1 != (PooledLogicalPacket*)zero) {
        p1->mUdpManager = (UdpManager*)zero;
        p1 = p1->mCreatedNext;
    }

    PooledLogicalPacket* p2 = mPoolAvailableRoot;   // the available ones are released
    while (p2 != (PooledLogicalPacket*)zero) {
        PooledLogicalPacket* curr = p2;
        p2 = p2->mAvailableNext;
        curr->Release();
    }

    while (mConnectionList != (UdpConnection*)zero) {
        mConnectionList->InternalDisconnect(zero, (char)zero, UdpConnection::cDisconnectReasonManagerDeleted);   // 0x005524e1
    }

    UdpConnection** pp = &mDisconnectPendingList;
    if (*pp != (UdpConnection*)zero) {
        do {
            UdpConnection* next = (*pp)->mDisconnectPendingNextConnection;
            (*pp)->Release(); // 0x0049cc96
            *pp = next;
        } while (*pp != (UdpConnection*)zero);
    }

    closesocket(mUdpSocket);   // 0x0056cfae
    WSACleanup();   // 0x0056cfa8

    int n;
    for (n = 0; n < 2; n++) {
        ::operator delete(mSendCryptBuffer[n]);  // 0x005c63b3
        ::operator delete(mReceiveCryptBuffer[n]);  // 0x005c63b3
    }

    HashTable<UdpConnection*>* hash = mAddressHashTable;
    if (hash != (HashTable<UdpConnection*>*)zero) {
        hash->~HashTable();
        ::operator delete(hash);  // 0x005c63b3
    }

    PriorityQueue<UdpConnection, __int64>* queue = mPriorityQueue;
    if (queue != (PriorityQueue<UdpConnection, __int64>*)zero) {
        ::operator delete(queue->mQueue);  // 0x005c63b3
        ::operator delete(queue);  // 0x005c63b3
    }

    int i = 0;
    if (mParams.packetHistoryMax > zero) {
        do {
            PacketHistoryEntry* node = mPacketHistory[i];
            if (node != (PacketHistoryEntry*)zero) {
                node->~PacketHistoryEntry(); // 0x00552209
                ::operator delete(node);  // 0x005c63b3
            }
            i++;
        } while (i < mParams.packetHistoryMax);
    }

    ::operator delete(mPacketHistory);  // 0x005c63b3

    SimulateQueueEntry* p7 = mSimulateQueueStart;
    while (p7 != (SimulateQueueEntry*)zero) {
        SimulateQueueEntry* next = p7->mNext;
        mSimulateQueueStart = next;
        p7->~SimulateQueueEntry(); // 0x00552209 (2003: delete entry, the simulate queue)
        ::operator delete(p7);  // 0x005c63b3
        p7 = mSimulateQueueStart;
    }
}
