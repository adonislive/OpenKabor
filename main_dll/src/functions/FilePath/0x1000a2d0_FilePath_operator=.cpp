#include "FilePath.h"

// 0x1000a2d0 -- the assignment that the compiler makes: calls the one of SharedString (0x1000a0a0) and returns *this. eqgfx has it only expanded in
// FilePath's constructor; eqmain has this copy.
// The pointer makes the compiler write the function out; the linker drops the pointer.
__declspec(selectany) FilePath& (FilePath::*g_writeOut_1000a2d0)(const FilePath&) = &FilePath::operator=;
