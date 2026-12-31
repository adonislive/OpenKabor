#include "SharedString.h"

// 0x1000a9f0 -- the constructor of SharedArray<char> from a length: an array of len characters that are not set to anything, with one user; no array
// when len is 0. The same function as eqgfx 0x1002aaf0 and eqgame 0x004d6991, without their checks of the memory.
template class SharedArray<char>;   // its constructor, from the header, is 0x1000a9f0
