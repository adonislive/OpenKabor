// COMPILE_FLAGS: /O1 /GR
// Not EqMobileEmitter's: the pack-file data / SharedArray code below.
// 0x004d6991 -- d3. d2 removed the local `idx` and that killed the EBP frame (FPO + mov ebp,0x608ca0
// + push ebp at both verifies + matching epilogue). But d2's byte-offset form
// `*(int*)((char*)&tbl + i*8)` let c2 CSE the two store addresses into `lea ecx,[eax*8+0x809520]`.
// The int-ARRAY index form gives two independent SIB stores = the original's exact 4 instructions.
// Keep BOTH: array indexing AND no local index web.
void __cdecl __verify(bool condition, const char* format, ...);   // definer's C++ declaration; 0x00564c00

extern "C" unsigned int g_0x00809924;
extern "C" int g_0x00809520[];


#include "SharedArray.h"   // SharedArray<char>::SharedT (eqgame RTTI, vtable 0x005e9790), built here with its inline ctor

template<>
inline SharedArray<char>::SharedT::SharedT(char* aT, int len)   // inline here, as eqgame (no call)
    : field_08(aT), field_0C(len)
{
}
typedef SharedArray<char>::SharedT SharedT_c;   // VC6 does not parse a call through the template-id (as 0x004d6a5d)

struct _PackFSData {   // the class (file label _PackFSData_PackFSData; 0x004d56df / 0x004d5787 call ??0_PackFSData@@QAE@I@Z); 0x004d6991
    int* ptr;
    _PackFSData(unsigned int bufferSize);
};

// 0x004d6991
_PackFSData::_PackFSData(unsigned int bufferSize)   // was PackFSData_t* PackFSData_t::g_0x004d6991(unsigned int) returning this
{
    ptr = 0;
    if (bufferSize) {
        void* buffer = ::operator new(bufferSize);  // 0x005c675d
        int const1 = (int)"..\\ffcreate2\\ff\\share.h";   // 0x00608cc8
        if (g_0x00809924 < 0x40) {
            g_0x00809520[g_0x00809924 * 2] = const1;
            g_0x00809520[g_0x00809924 * 2 + 1] = 0x1b0;
            g_0x00809924++;
        }
        int const2 = (int)"There was an error allocating memory.";   // 0x00608ca0
        if (!buffer) {
            __verify((bool)buffer, (const char*)(const2), "new T[ len ]");   // 0x00564c00; 0x00608c90
        }
        int* cb = (int*)new SharedT_c((char*)buffer, (int)bufferSize);  // 0x005c675d + the inline ctor: stores ??_7SharedT@?$SharedArray@D@@6B@ (0x005e9790)
        if (g_0x00809924 < 0x40) {
            g_0x00809520[g_0x00809924 * 2] = const1;
            g_0x00809520[g_0x00809924 * 2 + 1] = 0x1b2;
            g_0x00809924++;
        }
        if (!cb) {
            __verify((bool)cb, (const char*)(const2), "new SharedT( aT, len )");   // 0x00564c00; 0x00608c78
        }
        ptr = cb;
        cb[1]++;
    }
}
