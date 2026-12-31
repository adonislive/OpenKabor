// 0x00585cf0 CStmlWnd::ParseSTMLTableAttributes (Mac (CXStr, STable*), MMOBUGS (CXStr&, STable*)): reads a TABLE tag's attributes
// into the table: WIDTH, SUMMARY, CELLSPACING, CELLPADDING, BORDER, ALIGN (ParseTagAlign 0x00581a70) and BGCOLOR (ParseTagColor 0x00581650)
// Source shape: the attribute loop is a backward goto: attributeName and value are declared in the outer while body, so the goto runs
// their destructors and the next test is still in their scope; that keeps both destructors' rep = 0 stores, as eqgame has them (a while
// loop drops both; a while loop ending in continue keeps only value's)
#include <stdlib.h>  // atoi (the real C runtime header)
#include <ctype.h>  // iswspace (the real C runtime header)
#include "Interlocked.h"


struct CXStrH {                                // value
    int* rep;
    CXStrH() : rep(0) {}
    ~CXStrH();
};

struct CXStrA {                                // attributeName
    int* rep;
    CXStrA() : rep(0) {}
    ~CXStrA();
};

#include "CXStr.h"
inline CXStrH::~CXStrH() { if (rep) ((CXStr*)this)->FreeRep((int)rep); rep = 0; } // 0x00575dc0
inline CXStrA::~CXStrA() { if (rep) ((CXStr*)this)->FreeRep((int)rep); rep = 0; } // 0x00575dc0
#pragma inline_depth(0)
void tu_context_00585cf0(const CXStr& a) { CXStr b(a); }    // earlier function of the same source file (see 0x0058d2b0)
#pragma inline_depth()
struct CXStr_t_585cf0 { int* rep; int GetLength() { if (rep) return rep[2]; else return 0; } };   // this file's inline length accessor

typedef int (__cdecl *CheckFunc)(int);


#pragma optimize("t", on)

#include "CStmlWnd.h"
extern "C" char strings_ALIGN[];   // 0x0062ac74
void CStmlWnd::ParseSTMLTableAttributes(CXStr sourceText, STable* table)   // 0x00585cf0
{
    int currentPosition = ((CXStr_t_585cf0*)&CXStr("TABLE"))->GetLength();   // 0x0062ab18

    int currentChar = (this->*(int (CStmlWnd::*)(CXStr, int*))&CStmlWnd::FastForwardPastSpaces)(sourceText, &currentPosition);   // 0x00581f30 (re-typed: the caller's int result and argument types kept)
    int** ppAttrs = (int**)&table;   // the table's fields as ints, through the parameter's address
    int* attrs = *ppAttrs;

    while (currentPosition < (sourceText.rep ? ((int*)sourceText.rep)[2] : 0)) {
        {
        nextAttribute:
            if (iswspace(currentChar) != 0 || (short)currentChar == 0) goto attributesDone;  // 0x005ca2d1
            int colorValue;
            int alignmentValue;
            CXStrA attributeName;
            CXStrH value;
            currentChar = (this->*(int (CStmlWnd::*)(CXStr, CXStrA*, int*, CheckFunc, int))&CStmlWnd::GetNextTagPiece)(sourceText, &attributeName, &currentPosition, (CheckFunc)CStmlWnd::IsCharacterNotEquals, 1);   // 0x00582090 (re-typed: the caller's int result and argument types kept); 0x00584120
            if (((CXStr*)(&attributeName))->operator==((unsigned char*)("WIDTH"))) {            // WIDTH; 0x0062abe4
                currentChar = (this->*(int (CStmlWnd::*)(CXStr, int*, int*, int))&CStmlWnd::FastForwardPastQuotesAndGetNextTagPiece)(sourceText, (int*)&value, &currentPosition, 1);   // 0x005821b0 (re-typed: the caller's int result and argument types kept)
                attrs[8] = atoi(((CXStr*)(&value))->operator char*());  // 0x005c67f6; 0x00577e80
            } else if (((CXStr*)(&attributeName))->operator==((unsigned char*)(strings_ALIGN + 40))) {     // SUMMARY; 0x0062ac9c
                currentChar = (this->*(int (CStmlWnd::*)(CXStr, int*, int*, int))&CStmlWnd::FastForwardPastQuotesAndGetNextTagPiece)(sourceText, (int*)&value, &currentPosition, 1);   // 0x005821b0 (re-typed: the caller's int result and argument types kept)
                ((CXStr*)(((CXStrH*)(attrs + 0xe))))->operator=(*(CXStr*)&(value)); // 0x00576140
            } else if (((CXStr*)(&attributeName))->operator==((unsigned char*)(strings_ALIGN + 28))) {     // CELLSPACING; 0x0062ac90
                currentChar = (this->*(int (CStmlWnd::*)(CXStr, int*, int*, int))&CStmlWnd::FastForwardPastQuotesAndGetNextTagPiece)(sourceText, (int*)&value, &currentPosition, 1);   // 0x005821b0 (re-typed: the caller's int result and argument types kept)
                attrs[9] = atoi(((CXStr*)(&value))->operator char*());  // 0x005c67f6; 0x00577e80
            } else if (((CXStr*)(&attributeName))->operator==((unsigned char*)(strings_ALIGN + 16))) {     // CELLPADDING; 0x0062ac84
                currentChar = (this->*(int (CStmlWnd::*)(CXStr, int*, int*, int))&CStmlWnd::FastForwardPastQuotesAndGetNextTagPiece)(sourceText, (int*)&value, &currentPosition, 1);   // 0x005821b0 (re-typed: the caller's int result and argument types kept)
                attrs[0xa] = atoi(((CXStr*)(&value))->operator char*());  // 0x005c67f6; 0x00577e80
            } else if (((CXStr*)(&attributeName))->operator==((unsigned char*)(strings_ALIGN + 8))) {     // BORDER; 0x0062ac7c
                currentChar = (this->*(int (CStmlWnd::*)(CXStr, int*, int*, int))&CStmlWnd::FastForwardPastQuotesAndGetNextTagPiece)(sourceText, (int*)&value, &currentPosition, 1);   // 0x005821b0 (re-typed: the caller's int result and argument types kept)
                attrs[0xd] = atoi(((CXStr*)(&value))->operator char*());  // 0x005c67f6; 0x00577e80
            } else if (((CXStr*)(&attributeName))->operator==((unsigned char*)(strings_ALIGN))) {     // ALIGN; 0x0062ac74
                currentChar = (this->*(int (CStmlWnd::*)(CXStr, int*, int*, int))&CStmlWnd::FastForwardPastQuotesAndGetNextTagPiece)(sourceText, (int*)&value, &currentPosition, 1);   // 0x005821b0 (re-typed: the caller's int result and argument types kept)
                ParseTagAlign(*(CXStr*)&value, (ESTMLAlign*)&alignmentValue); // 0x00581a70
                attrs[0xc] = alignmentValue;
            } else if (((CXStr*)(&attributeName))->operator==((unsigned char*)("BGCOLOR"))) {     // BGCOLOR; 0x0062ab2c
                colorValue = attrs[0xb];
                currentChar = (this->*(int (CStmlWnd::*)(CXStr, int*, int*, int))&CStmlWnd::FastForwardPastQuotesAndGetNextTagPiece)(sourceText, (int*)&value, &currentPosition, 1);   // 0x005821b0 (re-typed: the caller's int result and argument types kept)
                ParseTagColor(*(CXStr*)&value, (unsigned long*)(&colorValue)); // 0x00581650
                attrs[0xb] = colorValue;
            }
            goto nextAttribute;   // backward jump over the declarations runs the destructors
        }
    attributesDone:
        currentChar = (this->*(int (CStmlWnd::*)(int*, CXStr))&CStmlWnd::GetNextChar)(&currentPosition, sourceText);   // 0x005825b0 (re-typed: the caller's int result and argument types kept)
    }
}
