
// 0x005821b0 CStmlWnd::FastForwardPastQuotesAndGetNextTagPiece (Mac FastForwardPastQuotesAndGetNextTagPiece(CXStr, CXStr*, int*, bool))

#include "Interlocked.h"

#include "CXStr.h"



#pragma optimize("t", on)

#include "CStmlWnd.h"
typedef unsigned short (CStmlWnd::*GetNextTagPiece_c)(CXStr, CXStr*, int*, void*, bool);   // left on purpose: GetNextTagPiece 0x00582090 called with this file's argument types
unsigned short CStmlWnd::FastForwardPastQuotesAndGetNextTagPiece(CXStr source, CXStr* outputBuffer, int* currentPosition, bool doSkipWhitespace)   // 0x005821b0
{
    FastForwardPastSpacesAndQuotes(source, currentPosition); // 0x00581fd0
    return (this->*(GetNextTagPiece_c)&CStmlWnd::GetNextTagPiece)(source, outputBuffer, currentPosition, (void*)CStmlWnd::IsCharacterNotQuotes, doSkipWhitespace);   // 0x00582090, 0x005821a0 (was the raw address); cast kept on purpose (measured): without it the argument types do not match the declaration (C2664)
}
