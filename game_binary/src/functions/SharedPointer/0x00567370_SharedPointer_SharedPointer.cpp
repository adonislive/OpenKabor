// COMPILE_FLAGS: /O1 /GR

// 0x00567370 SharedPointer_SharedPointer

void __cdecl __verify(bool condition, const char* format, ...);   // definer's C++ declaration; 0x00564c00

extern "C" int g_0x00809924;  // __vflStackTop
extern "C" int g_0x00809520[];  // errorBuffer

#include "Share.h"   // Share<std::map<...>>::SharedT (eqgame RTTI, vtable 0x005e97b0), built here with its inline ctor

#pragma optimize("t", on)

template<>
inline Share<std::map<unsigned long, _PackFileKey, std::less<unsigned long>, std::allocator<_PackFileKey> > >::SharedT::SharedT(std::map<unsigned long, _PackFileKey, std::less<unsigned long>, std::allocator<_PackFileKey> >* pNewT)   // inline here, as eqgame (no call); after the "t" pragma, so the compiler-made ??_G / vtable copies are the /Ot form (eqgame 0x00567400)
    : field_08(pNewT)
{
}
typedef Share<std::map<unsigned long, _PackFileKey, std::less<unsigned long>, std::allocator<_PackFileKey> > >::SharedT SharedT_map;   // the alias as 0x00567400
struct SharedPointer_t {
    int* ptr;
    SharedPointer_t(int* dataPtr);   // 0x00567370 the ctor (its file is named SharedPointer_SharedPointer)
};

// 0x00567370
SharedPointer_t::SharedPointer_t(int* dataPtr)
{
    ptr = 0;
    if (dataPtr) {
        dataPtr = (int*)new SharedT_map((std::map<unsigned long, _PackFileKey, std::less<unsigned long>, std::allocator<_PackFileKey> >*)dataPtr);  // 0x005c675d + the inline ctor: stores ??_7SharedT@?$Share@V?$map@... (0x005e97b0)
        int idx = g_0x00809924;
        if ((unsigned int)idx < 0x40) {
            g_0x00809520[idx * 2] = (int)"C:\\eq\\FFCREATE2\\ff\\share.h";   // 0x00628d34
            g_0x00809520[idx * 2 + 1] = 0x102;
            g_0x00809924 = idx + 1;
        }
        if (!dataPtr) {
            __verify(0, "There was an error allocating memory.", "new SharedT( pNewT )");   // 0x00564c00; 0x00608ca0; 0x00628d1c
        }
        ptr = dataPtr;
        dataPtr[1]++;
    }
    return;
}
#pragma optimize("", on)
