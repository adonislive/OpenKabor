// COMPILE_FLAGS: /O2
// PackFS: a variable with a value, and a constant that no code of the DLL uses. eqgfx_dx8.dll's PackFS_data.cpp has the same two; there too the
// constant (0x100c77ec) stands right before the pack files' class tables.

char _initCS = 1;                                   // 0x10057af4 (the Mac client's name): 1 until PackFS::PackFS has run
extern const unsigned int g_0x100514b8 = 0x20000;             // 0x100514b8  no code of the DLL uses it; eqgfx's addFileSystem
                                                              // compares a pack's version with the same number
