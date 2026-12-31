// SharedString.h -- the 8 B shared string of the PackFS code. Name from the Mac
// symbols (SharedString::SharedString(char const*); FilePath::FilePath(SharedString const&)); eqgame has no RTTI for it
// (no vtable). Its character array is a SharedArray<char>::SharedT (eqgame RTTI, vtable 0x005e9790; SharedArray.h).
// Ctors: 0x004d56df (const char*: strlen, a len + 1 array, strcpy), 0x00565700 (default: the same with a null path).
// The dtor is inline (decrementReferenceCount on the array); its out-of-line copy is 0x004d577b (compiler_generated.txt
// folds the files' copies onto it). Field names as the definer 0x004d56df names them.
#ifndef SHAREDSTRING_H
#define SHAREDSTRING_H

#include "SharedArray.h"

struct SharedString {
    SharedString(const char* path);     // 0x004d56df
    SharedString();                     // 0x00565700
    ~SharedString() { if (m_pfs) m_pfs->decrementReferenceCount(); }   // out-of-line copy 0x004d577b
    SharedString& operator=(const SharedString& src);   // 0x004d574a (shares src's array, copies m_flag; MMOBUGS's and Mac's form; ours: copyStringReference)
    SharedArray<char>::SharedT* m_pfs;  // +0x00 the shared character array
    int m_flag;                         // +0x04
};

#endif // SHAREDSTRING_H
