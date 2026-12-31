// 0x0055566c PointerDeque<const LogicalPacket>::PopLeft (2003 PointerDeque.hpp)
#include "PointerDeque.h"   // UdpLibrary::PointerDeque (UDP)
struct CircularQueue_566c {
    int field_0;
    void** buffer;
    int count;
    int capacity;
    int head;
};
namespace UdpLibrary {
class LogicalPacket;
// 0x0055566c
template<> const LogicalPacket* PointerDeque<const LogicalPacket>::PopLeft() {   // UDP; 0x0055566c
    int cnt = ((CircularQueue_566c*)this)->count;
    if (!cnt)
        return 0;
    int h = ((CircularQueue_566c*)this)->head;
    void* item = ((CircularQueue_566c*)this)->buffer[h];
    ((CircularQueue_566c*)this)->head = (h + 1) % ((CircularQueue_566c*)this)->capacity;
    ((CircularQueue_566c*)this)->count = cnt - 1;
    return (const LogicalPacket*)item;
}
}   // namespace UdpLibrary
