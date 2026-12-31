// 0x00556d46 copyAndProcessObject
// Target: __EH_prolog + NRVO return (no volatile done — compiler emits state variable)

struct Creator {   // the ref-counted value class (BitArray family)
    int field_0;
    int field_4;
    Creator(const Creator& src);             // 0x00556b7c copy ctor
    Creator* subtractCollections(Creator* other);   // 0x00556ca9 mergeCollections (was mergeWith(int))
    ~Creator();                              // 0x00556bf1
};

Creator operator|(const Creator& src, const Creator& merge)   // 0x00556d46 copyAndProcessObject (was the free stand-in g_0x00556d46 on ObjRef_cpao: 0x00556f16 calls it as |)
{
    Creator temp(src);
    temp.subtractCollections((Creator*)&merge);   // 0x00556ca9
    return temp;
}
