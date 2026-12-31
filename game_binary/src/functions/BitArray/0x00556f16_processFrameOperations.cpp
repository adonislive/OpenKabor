// 0x00556f16 processFrameOperations
// __cdecl, NRVO returning Creator by value, SEH (__EH_prolog), 7 destructible locals

struct Collection;

struct Creator {
    Collection* pObj;
    int field4;

    Creator(int initFlag, int initParam);            // 0x00556b47
    __declspec(nothrow) Creator(const Creator& src); // 0x00556b7c
    ~Creator();                                      // 0x00556bf1
    Creator& operator=(Creator rhs);                 // 0x00556b92

    Creator* mergeCollections(Creator* other);   // 0x00556c15 mergeCollections (was mergeWith(const Creator&))
};

struct CompareObj;   // the definers' parameter types (0x004b4bc8 / 0x004b4c10)
struct SomeObj;
int __cdecl compareObjects(CompareObj* a, int* b);   // the definer's declaration (?compareObjects@@YAHPAUCompareObj@@PAH@Z, 0x004b4bc8 compareObjects)
int __cdecl hasMoreObjects(SomeObj* a, int* b);   // the definer's declaration (?hasMoreObjects@@YAHPAUSomeObj@@PAH@Z, 0x004b4c10 hasMoreObjects)
typedef int (__cdecl* Creator_cmp)(const Creator* a, const Creator& b);   // this file's own types for the two calls

Creator operator^(const Creator& lhs, const Creator& rhs);  // 0x00556e0c
Creator operator&(const Creator& lhs, const Creator& rhs);  // 0x00556d9f
Creator operator|(const Creator& lhs, const Creator& rhs);  // 0x00556d46

Creator modInverse(const Creator& a, const Creator& b)   // 0x00556f16
{
    Creator obj0(1, 0);
    Creator obj1(0, 0);
    Creator obj2(b);
    Creator obj3(a);
    Creator obj4(0, 0);
    Creator obj5(0, 0);

    while (((Creator_cmp)compareObjects)(&obj3, Creator(0, 0))) {   // 0x004b4bc8
        obj4 = obj2 ^ obj3;
        obj5 = obj2 | (obj4 & obj3);
        obj2 = obj3;
        obj3 = obj5;
        obj5 = obj0;
        obj0 = obj1 | (obj0 & obj4);
        obj1 = obj5;
    }

    if (((Creator_cmp)hasMoreObjects)(&obj1, Creator(0, 0))) {   // 0x004b4c10
        obj1.mergeCollections((Creator*)&b);   // 0x00556c15
    }

    return obj1;
}
