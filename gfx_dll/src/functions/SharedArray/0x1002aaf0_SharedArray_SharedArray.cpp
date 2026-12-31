// 0x1002aaf0 SharedArray<char>::SharedArray(unsigned int): an array of `len` characters that are not set to anything, with one user; none when
// `len` is 0. Without memory the program ends (__verify 0x10085580).
// The same function as eqgame 0x004d6991.
#include "SharedString.h"

template class SharedArray<char>;   // its constructor, from the header, is 0x1002aaf0
