#include "PointerDeque.h"   // UdpLibrary::PointerDeque (UDP)
// 0x005559a3 PointerDeque<const LogicalPacket>::Expand (2003 PointerDeque.hpp)
// Source shape: the grow size is read through a volatile, so it is loaded on its own.
extern "C" void* __cdecl memcpy(void*, const void*, unsigned int);
void* __cdecl operator new(unsigned int);
void __cdecl operator delete(void*);

struct Queue_59a3 {
    int growSize;     // +0x00
    int* buffer;      // +0x04
    int count;        // +0x08
    int capacity;     // +0x0C
    int head;         // +0x10

};

namespace UdpLibrary {
class LogicalPacket;
// 0x005559a3
template<> void PointerDeque<const LogicalPacket>::Expand() {   // UDP; 0x005559a3
    int newCap = ((Queue_59a3*)this)->capacity;
    int grow = *(volatile int*)&((Queue_59a3*)this)->growSize;
    int items = newCap;
    newCap += grow;
    items -= ((Queue_59a3*)this)->head;
    ((Queue_59a3*)this)->capacity = newCap;
    int* newBuffer = (int*)operator new(newCap * 4);
    if (items < ((Queue_59a3*)this)->count) {
        memcpy(newBuffer, ((Queue_59a3*)this)->buffer + ((Queue_59a3*)this)->head, items * 4);
        memcpy(newBuffer + items, ((Queue_59a3*)this)->buffer, (((Queue_59a3*)this)->count - items) * 4);
    } else {
        memcpy(newBuffer, ((Queue_59a3*)this)->buffer + ((Queue_59a3*)this)->head, ((Queue_59a3*)this)->count * 4);
    }
    operator delete(((Queue_59a3*)this)->buffer);
    ((Queue_59a3*)this)->head = 0;
    ((Queue_59a3*)this)->buffer = newBuffer;
}
}   // namespace UdpLibrary
