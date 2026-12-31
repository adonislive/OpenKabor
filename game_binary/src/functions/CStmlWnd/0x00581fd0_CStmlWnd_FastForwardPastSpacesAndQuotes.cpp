
// 0x00581fd0 FastForwardPastSpacesAndQuotes
// The shape of 0x00581f30 CStmlWnd::FastForwardPastSpaces, with one more GetNextChar 0x005825b0 after the loop
// Inline SEH (/Ot), CXStr by value

#include "Interlocked.h"

extern "C" int __cdecl iswspace(unsigned short);  // 0x005ca2d1 _iswspace (the library_names.h prototype, wint_t = unsigned short)

#include "CXStr.h"


#pragma optimize("t", on)

// 0x00581fd0 FastForwardPastSpacesAndQuotes
#include "CStmlWnd.h"
unsigned short CStmlWnd::FastForwardPastSpacesAndQuotes(CXStr sourceText, int* currentPosition)   // 0x00581fd0
{
    int nextChar;
    do {
        nextChar = this->GetNextChar(currentPosition, sourceText);   // 0x005825b0
    } while (iswspace(nextChar));  // 0x005ca2d1; the stand-in's int (int) kept
    nextChar = (this->*(unsigned int (CStmlWnd::*)(int*, CXStr))&CStmlWnd::GetNextChar)(currentPosition, sourceText);   // 0x005825b0; cast kept on purpose (measured): without it the code differs
    return (unsigned short)nextChar;
}
