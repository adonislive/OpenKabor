// 0x1002abd0 SharedArray<char>::getStringLength: how many characters the array has, for a string with its end byte; 0 without an array.
// The same function as eqgame 0x004d6b1c (PackFSData::getStringLength).
#include "SharedString.h"

template class SharedArray<char>;   // getStringLength, from the header, is 0x1002abd0
