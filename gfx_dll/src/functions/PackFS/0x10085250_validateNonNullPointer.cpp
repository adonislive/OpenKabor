// The same code as eqgame 0x00567f60 (functions/SharedPointer/0x00567f60_validateNonNullPointer.cpp).
// 0x10085250 validateNonNullPointer: gives back the pointer that a `new` gave; NULL ends the program (__verify 0x10085580, "There was an error
// allocating memory."). It is a template in Verify.h, with a copy for each type; the linker folds the copies into this one.
#include "Share.h"
#include "SharedArray.h"

// The copies for two types that no file in front of this one writes out (addFileSystem 0x100825d0 calls them, but only declares them): so they
// stay in the link, at their place behind 0x100851b0. The pointers make the compiler write them out; the linker drops the pointers.
typedef Share<_PackFSData>::SharedT PackFSDataSharedT;
typedef SharedArray<_PackFileKey>::SharedT PackFileKeySharedT;
__declspec(selectany) PackFSDataSharedT* (__cdecl *g_writeOut_validateNonNullPointer)(PackFSDataSharedT*, const char*, int) = validateNonNullPointer;
__declspec(selectany) PackFileKeySharedT* (__cdecl *g_writeOut_validateNonNullPointer_2)(PackFileKeySharedT*, const char*, int) = validateNonNullPointer;
