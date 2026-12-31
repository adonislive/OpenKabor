// EQ_Container.h -- shared class header. The Type 1 item, a bag; `new 0x114`. No vtable.

#ifndef EQ_CONTAINER_H
#define EQ_CONTAINER_H

#include "EQ_Item.h"

class EQ_Container : public EQ_Item {   // 0x114 bytes, Type 1
public:
    EQ_Item*      items[10];        // +0x0E4  Zeal Item[10]; keep ours, it is already in use
    unsigned char Combine;          // +0x10C  switch in OpenWorldContainer and OpenContainer; 2 is a quiver (ModifyAttackSpeed)
    unsigned char Capacity;         // +0x10D  printed "Capacity: %d"; bounds every slot loop
    unsigned char isOpen;           // +0x10E  Zeal IsOpen, but a member cannot share the name of the method IsOpen(); keep ours
    unsigned char SizeCapacity;     // +0x10F  printed "Size Capacity: %s"; CanGoInBag; msg_chest_lock stores 10
    unsigned char WeightReduction;  // +0x110  printed "Weight Reduction: %d%%"; cur_encumbrance; a quiver's ranged haste
    unsigned char Unknown111[3];    // +0x111  still unknown because nothing in our code reads or writes it

    EQ_Container();                   // 0x004cd76f  (26B)  — zeros items[] and isOpen
    ~EQ_Container();                  // 0x004cd789  (36B)  — frees each non-null items[i]
    unsigned char Open();             // 0x004cd7ad  (24B)  — flips isOpen 0->1
    unsigned char Close();            // 0x004cd7c5  (24B)  — flips isOpen 1->0
    unsigned char IsOpen();           // 0x004cd7dd  (11B)  — returns (isOpen == 1); unsigned char, as MMOBUGS's list declares it
};

#endif // EQ_CONTAINER_H
