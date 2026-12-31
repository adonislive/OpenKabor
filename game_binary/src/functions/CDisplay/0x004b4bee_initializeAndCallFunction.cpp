// 0x004b4bee initializeAndCallFunction
// member function (ECX=this), 2 stack params, EBP frame (/Oy-)
// 4 args to the cdecl callee: the hidden result pointer, src, this+8, this
// the by-value Creator result (was int initializeAndCallFunction(int param1, int param2) returning param1)

struct ObjRef_t;
struct Creator {   // the ref-counted value class (BitArray family): copy 0x00556b7c, dtor 0x00556bf1
    int field_0;
    int field_4;
    Creator(const Creator& src);
    ~Creator();
};
Creator modPow(Creator* baseValue, Creator* exponent, ObjRef_t* modulus);   // 0x0055742b (its definer's three parameters)

struct S_004b4bee {
    char pad[8];
    int subobj;
    Creator initializeAndCallFunction(Creator* src);   // 0x004b4bee
};

#pragma optimize("y", off)
Creator S_004b4bee::initializeAndCallFunction(Creator* src)   // 0x004b4bee
{
    return modPow(src, (Creator*)&subobj, (ObjRef_t*)this);   // 0x0055742b
}
#pragma optimize("", on)
