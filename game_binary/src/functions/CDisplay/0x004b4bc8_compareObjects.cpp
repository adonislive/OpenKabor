
// 0x004b4bc8 - compareObjects
// 2-field class, extern ctor + extern copy ctor + inline empty dtor
// Passed by value to compareObjectsWithNullCheck (thiscall)


struct CompareObj {
};
struct Creator {   // the ref-counted value class (BitArray family): ctor 0x00556b47, copy 0x00556b7c, dtor 0x00556bf1
    int field0;
    int field1;
    Creator(const Creator& o);              // 0x00556b7c
    ~Creator();                             // 0x00556bf1
    int compareObjectsWithNullCheck(Creator other);   // 0x00556acc
};

int __cdecl compareObjects(CompareObj* objectContext, int* targetObject)   // 0x004b4bc8
{
    return ((Creator*)objectContext)->compareObjectsWithNullCheck(*(Creator*)targetObject) != 0;   // 0x00556acc (definer's parameter is its ObjRef)
}
