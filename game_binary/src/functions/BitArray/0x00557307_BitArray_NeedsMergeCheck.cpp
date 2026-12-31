
// 0x00557307 BitArray_NeedsMergeCheck
// Pattern: by-value struct pass with copy ctor under /GX
// 3 PUSH ECX = 8B struct + 4B EH state
// copyObjectReference 0x00556b7c = copy ctor (member function, RET 4)
// compareObjectsWithNullCheck 0x00556acc = member function, RET 8 (takes struct by value)

struct ObjRef;   // this function's parameter type (its own name ?BitArray_NeedsMergeCheck@@YAHPAUCmpObj@@PAUObjRef@@@Z, spelled by 0x0055728a)
struct Creator {   // the ref-counted value class (BitArray family): ctor 0x00556b47, copy 0x00556b7c, dtor 0x00556bf1
    int field0;
    int field1;
    Creator(const Creator& o);              // 0x00556b7c
    ~Creator();                             // 0x00556bf1
    int compareObjectsWithNullCheck(Creator other);   // 0x00556acc
};

struct CmpObj {
};

int __cdecl BitArray_NeedsMergeCheck(CmpObj* obj, ObjRef* refObj)   // 0x00557307
{
    return ((Creator*)(obj))->compareObjectsWithNullCheck(*(Creator*)refObj) >= 0; // 0x00556acc
}
