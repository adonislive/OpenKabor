extern int g_0x00809964;

// 0x00565e30 FlagContainer_initializeFlagContainer
// The same shape as 0x00565f00 HashMap::HashMap
extern "C" int g_0x00809960;

namespace std { class _Lockit { public: _Lockit(); ~_Lockit(); }; }   // 0x005d7f90 ??0_Lockit@std@@QAE@XZ / 0x005d802c ??1_Lockit@std@@QAE@XZ (libcpmt xlock.obj, as library_names.h)
typedef std::_Lockit FCLock;

struct FCData {
    char byte0;   // +0
    char byte1;   // +1
    char pad[2];  // +2-3
    int* node;    // +4
    char flag;    // +8
    char pad2[3]; // +9-B
    int count;    // +C

    FCData* initializeFlagContainer(char* p1, char* p2);   // 0x00565e30
};

#pragma optimize("t", on)
FCData* FCData::initializeFlagContainer(char* p1, char* p2)   // 0x00565e30
{
    byte0 = *p2;
    byte1 = *p1;
    flag = 0;

    FCLock lock;

    if (*(int**)&g_0x00809960 == 0) {
        int* root = (int*)::operator new(0x18);
        root[1] = 0;
        root[5] = 1;
        *(int**)&g_0x00809960 = root;
        root[0] = 0;
        (*(int**)&g_0x00809960)[2] = 0;
    }

    (*(int*)&g_0x00809964)++;
    int* globalRoot = *(int**)&g_0x00809960;
    int* newNode = (int*)::operator new(0x18);
    newNode[1] = (int)globalRoot;
    newNode[5] = 0;
    node = newNode;
    count = 0;
    newNode[0] = (int)newNode;
    node[2] = (int)node;

    return this;
}
#pragma optimize("", on)
