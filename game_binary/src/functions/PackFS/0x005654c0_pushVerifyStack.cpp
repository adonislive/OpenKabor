#include "EQPlayer.h"
#include "EQ_PC.h"


// 0x005654c0 pushVerifyStack (our name; no source names it; our earlier name logErrorMessage): it pushes its
// two arguments, a file and a line (its caller PackFS::addFileSystem 0x00564f60 declares them so), onto the verify stack that
// __verify 0x00564c00 reads for its message and pops. Mac's verify.o calls that stack ___vflStack.
extern "C" int g_0x00809924;
extern "C" int g_0x00809520[];
#pragma optimize("t", on)
extern "C" int __cdecl pushVerifyStack(int file, int line) {   // 0x005654c0
    int idx = g_0x00809924;
    if ((unsigned int)idx < 0x40) {
        g_0x00809520[idx * 2] = file;
        g_0x00809520[idx * 2 + 1] = line;
        g_0x00809924 = idx + 1;
    }
    return 0;
}
#pragma optimize("", on)
