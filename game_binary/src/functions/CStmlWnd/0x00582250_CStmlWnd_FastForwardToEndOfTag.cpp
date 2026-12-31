// 0x00582250 CStmlWnd::FastForwardToEndOfTag (Mac FastForwardToEndOfTag(CXStr, CXStr*, int*, char))
// The shape of 0x00582090 CStmlWnd::GetNextTagPiece: the CXStr by value, its copy ctor inline.
// Source shape: (short)currentChar inline (no named short) keeps curChar in ESI; the else branch passes the full int (no MOVSX).

#include <ctype.h>  // toupper (the real C runtime header)
#include "Interlocked.h"


#include "CXStr.h"


#pragma optimize("t", on)
#include "CStmlWnd.h"
unsigned short CStmlWnd::FastForwardToEndOfTag(CXStr sourceText, CXStr* outputBuffer, int* currentPosition, char terminatorChar)   // 0x00582250
{
    unsigned int currentChar = (this->*(unsigned int (CStmlWnd::*)(int, CXStr))&CStmlWnd::GetThisChar)(*currentPosition, (*(CXStr*)&sourceText));   // 0x00582640 (definer returns unsigned short)
    bool inQuotes = false;
    while ((currentChar & 0xFFFF) != (int)terminatorChar) {
        if ((short)currentChar == 0) break;
        if ((short)currentChar == 0x22) inQuotes = !inQuotes;
        if (!inQuotes) {
            outputBuffer->operator+=((unsigned short)(toupper(currentChar & 0xFFFF)));  // 0x005c950e; 0x005774c0
        } else {
            outputBuffer->operator+=((unsigned short)(currentChar)); // 0x005774c0
        }
        currentChar = (this->*(unsigned int (CStmlWnd::*)(int*, CXStr))&CStmlWnd::GetNextChar)(currentPosition, (*(CXStr*)&sourceText));   // 0x005825b0 (definer returns unsigned short)
    }
    return (unsigned short)currentChar;
}
#pragma optimize("", on)
