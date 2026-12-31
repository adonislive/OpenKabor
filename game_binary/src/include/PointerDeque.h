// PointerDeque.h -- UdpLibrary's pointer deque (source UDP).
// The 2003 UdpLibrary source's PointerDeque.hpp, class template PointerDeque<T>; the field layout is the 2003 one
// exactly. eqgame has one instantiation, PointerDeque<const LogicalPacket> (the reliable channel's queue of logical
// packets, released through vtable slot 1); its members are explicit specializations, one per file (
// template form). 0x14 bytes.
#ifndef POINTERDEQUE_H
#define POINTERDEQUE_H

namespace UdpLibrary {

template<class T> class PointerDeque {
public:
    PointerDeque() {                                        // inline: UdpReliableChannel's ctor news the one queue (64 per page)
        mEntriesPerPage = 0x40;
        mEntries = 0;
        mOffsetLeft = 0;
        mEntriesMax = 0;
        mEntriesCount = 0;
    }
    T* PopLeft();                                           // 0x0055566c
    void PushRight(T* obj);                                 // 0x00555693
    void Expand();                                          // 0x005559a3

    int mEntriesPerPage;                                    // +0x00
    T** mEntries;                                           // +0x04
    int mEntriesCount;                                      // +0x08
    int mEntriesMax;                                        // +0x0c
    int mOffsetLeft;                                        // +0x10
};                                                          // 0x14 bytes

}   // namespace UdpLibrary

#endif // POINTERDEQUE_H