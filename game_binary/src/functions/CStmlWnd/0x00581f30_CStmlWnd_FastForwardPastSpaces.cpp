
// 0x00581f30 CStmlWnd::FastForwardPastSpaces (MMOBUGS FastForwardPastSpaces(CXStr&, int*))
// member function, SEH frame, CXStr by value

#include "Interlocked.h"

extern "C" int __cdecl iswspace(unsigned short);  // 0x005ca2d1 _iswspace (the library_names.h prototype, wint_t = unsigned short)

#include "CXStr.h"


#pragma optimize("t", on)

#include "CStmlWnd.h"
unsigned short CStmlWnd::FastForwardPastSpaces(CXStr sourceText, int* currentPosition)   // 0x00581f30
{
    int nextChar;
    do {
        nextChar = (this->*(unsigned int (CStmlWnd::*)(int*, CXStr))&CStmlWnd::GetNextChar)(currentPosition, sourceText);   // 0x005825b0 (header declares unsigned short; the caller uses the full register); cast kept on purpose (measured): without it the code differs
    } while (iswspace(nextChar));  // 0x005ca2d1; the stand-in's int (int) kept
    return (unsigned short)nextChar;
}
