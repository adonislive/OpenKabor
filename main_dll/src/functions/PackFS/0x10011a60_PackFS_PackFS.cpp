#include <windows.h>
#include "PackFS.h"
#include "_PackFSData.h"   // _initCS, _packfsCS

// 0x10011a60 -- the constructor: the first PackFS makes the critical section of the pack files ready. The same function as eqgfx 0x100825a0.
PackFS::PackFS()
{
    if (_initCS) {   // 0x10057af4
        InitializeCriticalSection(&_packfsCS);   // 0x1005e210
        _initCS = 0;   // 0x10057af4
    }
}
