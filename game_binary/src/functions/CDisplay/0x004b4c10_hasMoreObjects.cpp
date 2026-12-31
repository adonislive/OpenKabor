
// 0x004b4c10 - hasMoreObjects
#pragma optimize("y", off)

struct Creator {   // the ref-counted value class (BitArray family): ctor 0x00556b47, copy 0x00556b7c, dtor 0x00556bf1
    int field0;
    int field1;
    Creator(const Creator& o);              // 0x00556b7c
    ~Creator();                             // 0x00556bf1
    int compareObjectsWithNullCheck(Creator other);   // 0x00556acc
};

struct SomeObj {
    int compareObjectsWithNullCheck(Creator ref);  // thiscall, RET 8
};

int __cdecl hasMoreObjects(SomeObj* objectType, int* objectIterator)   // 0x004b4c10
{
    int result = ((Creator*)(objectType))->compareObjectsWithNullCheck(*(Creator*)objectIterator); // 0x00556acc
    return result < 0;
}
