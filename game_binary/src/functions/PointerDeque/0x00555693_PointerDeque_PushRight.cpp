
// 0x00555693 PointerDeque<const LogicalPacket>::PushRight (2003 PointerDeque.hpp; our earlier name QueueAddItem)
struct stub_00555693_t_v {
    int pad_0;
    void** items;    // +0x04
    int count;       // +0x08
    int capacity;    // +0x0C
    int head;        // +0x10
};
#include "PointerDeque.h"   // UdpLibrary::PointerDeque (UDP)
// 0x00555693
namespace UdpLibrary {
class LogicalPacket;
template<> void PointerDeque<const LogicalPacket>::PushRight(const LogicalPacket* item)   // UDP
{
    if (((stub_00555693_t_v*)this)->count >= ((stub_00555693_t_v*)this)->capacity)
        this->Expand();
    ((stub_00555693_t_v*)this)->items[(((stub_00555693_t_v*)this)->head + ((stub_00555693_t_v*)this)->count) % ((stub_00555693_t_v*)this)->capacity] = (void*)item;
    ((stub_00555693_t_v*)this)->count++;
}
}   // namespace UdpLibrary
