extern int g_0x00809968;

// 0x00565f00 HashMap::HashMap
extern "C" int g_0x0080996c;

namespace std { class _Lockit { public: _Lockit(); ~_Lockit(); }; }   // 0x005d7f90 ??0_Lockit@std@@QAE@XZ / 0x005d802c ??1_Lockit@std@@QAE@XZ (libcpmt xlock.obj, as library_names.h)
typedef std::_Lockit HMLock;

struct HMData_v {
    char compare;    // +0
    char hash;       // +1
    char pad1[2];    // +2-3
    int* node;       // +4
    char active;     // +8
    char pad2[3];    // +9-B
    int count;       // +C
};

#pragma optimize("t", on)
#include "HashMap.h"
// 0x00565f00
HashMap::HashMap(char* hashFunc, char* compareFunc)   // 0x00565f00 the ctor
{
    ((HMData_v*)this)->compare = *compareFunc;
    ((HMData_v*)this)->hash = *hashFunc;
    ((HMData_v*)this)->active = 0;

    HMLock lock;

    if (*(int**)&g_0x0080996c == 0) {
        int* root = (int*)::operator new(0x20);
        root[1] = 0;
        root[7] = 1;
        *(int**)&g_0x0080996c = root;
        root[0] = 0;
        (*(int**)&g_0x0080996c)[2] = 0;
    }

    (*(int*)&g_0x00809968)++;
    int* globalRoot = *(int**)&g_0x0080996c;
    int* newNode = (int*)::operator new(0x20);
    newNode[1] = (int)globalRoot;
    newNode[7] = 0;
    ((HMData_v*)this)->node = newNode;
    ((HMData_v*)this)->count = 0;
    newNode[0] = (int)newNode;
    ((HMData_v*)this)->node[2] = (int)((HMData_v*)this)->node;

    return;
}
#pragma optimize("", on)
