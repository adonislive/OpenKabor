#include "CStmlWnd.h"
#include <ctype.h>  // iswspace (the real C runtime header)
#include "CXStr.h"
// 0x00582090 CStmlWnd::GetNextTagPiece (Mac GetNextTagPiece(CXStr, CXStr*, int*, bool (*)(wchar_t), bool))
// SEH frame, CXStr by value param, function-pointer terminator,
// optional whitespace skip, optional extra char fetch when terminator==0x5821a0

#include "Interlocked.h"


typedef bool (__cdecl *CheckFunc)(unsigned short);   // Mac / PPC: bool (*)(wchar_t); VC6 wchar_t = unsigned short (the binary pushes the character unextended)




#pragma optimize("t", on)

unsigned short CStmlWnd::GetNextTagPiece(CXStr sourceText, CXStr* outputBuffer,   // 0x00582090
                                     int* currentPosition, CheckFunc terminationCheckFunc,
                                     bool skipWhitespace)
{
    unsigned short currentChar = ((CXStr*)&sourceText)->GetUnicode(*currentPosition);   // 0x005762c0
    while (terminationCheckFunc(currentChar)) {
        if (skipWhitespace) {
            if (!iswspace(currentChar)) {  // 0x005ca2d1
                outputBuffer->operator+=(currentChar); // 0x005774c0
            }
        } else {
            outputBuffer->operator+=(currentChar); // 0x005774c0
        }
        currentChar = this->GetNextChar(currentPosition, sourceText);   // 0x005825b0
    }

    if ((void*)terminationCheckFunc == (void*)CStmlWnd::IsCharacterNotQuotes) {   // 0x005821a0 (was the raw address, now the helper's symbol so the link keeps it)
        currentChar = this->GetNextChar(currentPosition, sourceText);   // 0x005825b0
    }

    return currentChar;
}

// 0x005821a0 CStmlWnd::IsCharacterNotQuotes (MMOBUGS static bool IsCharacterNotQuotes(unsigned short); Mac IsCharacterNotQuotes(wchar_t)), the terminator helper
bool CStmlWnd::IsCharacterNotQuotes(unsigned short character) {   // 0x005821a0
    return character != 0x22;
}
