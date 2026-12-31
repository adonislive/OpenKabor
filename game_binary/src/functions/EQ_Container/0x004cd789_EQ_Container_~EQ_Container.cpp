
// 0x004cd789 EQ_Container_~EQ_Container
#include "EQ_Container.h"

EQ_Container::~EQ_Container() {   // 0x004cd789
    int i = 10; EQ_Item** p2 = items;
    do { if(*p2) { ::operator delete((void*)*p2); } *p2 = 0; p2++; i--; } while(i);  // 0x005c63b3
}
