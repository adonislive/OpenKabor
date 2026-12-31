// CParseTokensXML::Accept (0x005ac590) -- unless there is an error already, reads the next token (NextToken 0x005abe50) and, when it
// is not the one expected, sets the error "Expecting <its name>" (SetError 0x005ac450); true while there is no error
// (Mac bool Accept(ETokTypeXML); MMOBUGS EQClasses.h:3641, commented out there)
#pragma optimize("t", on)
#include "CParseTokensXML.h"
extern "C" const char* __cdecl CParseTokenXML_getXmlTokenName(int token);  // 0x005ac5d0; the token's name (no attested name)

bool CParseTokensXML::Accept(ETokTypeXML expectedToken)   // 0x005ac590
{
    if (!this->HasError) {
        ETokTypeXML actualToken = this->Tokenizer->NextToken();   // 0x005abe50
        if (actualToken != expectedToken) {
            SetError("Expecting %s",CParseTokenXML_getXmlTokenName(expectedToken)); // 0x005ac5d0; 0x005ac450; 0x0062b7dc
        }
    }
    return this->HasError == 0;
}
