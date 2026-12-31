// CParseTokensXML.h -- shared class header.
// The token-stream base of CXMLSOMParser (XMLParse.o on the Mac): Accept checks the next token, SetError reports
// "[Line:%d Source:...]" errors, StartFileBased loads a file through CXFileXML. Members and types from MMOBUGS
// (EQClasses.h) and the Mac. Layout from StartFileBased 0x005ad3c0 and the dtor 0x005ad660: the tokenizer at +0x00, the
// error flag at +0x04, the error message at +0x08, a CXStr array at +0x0C, the current file at +0x28, the start tag's name
// at +0x2C.
#ifndef CPARSETOKENSXML_H
#define CPARSETOKENSXML_H

#include "CXStr.h"
#include "ArrayClass2.h"
#include "CParseTokXML.h"

class CParseTokensXML {
public:
    CParseTokensXML()                                           // inline (CXMLSOMParser's ctor, inline in XMLRead 0x005ad890)
    {
        HasError = false;
        Tokenizer = 0;
    }
    ~CParseTokensXML()                                          // inline; its out-of-line copy 0x005ad660
    {
        delete Tokenizer;
    }
    bool Accept(ETokTypeXML type);                              // 0x005ac590
    void __cdecl SetError(const char* format, ...);             // 0x005ac450
    CXStr GetCurFile();                                         // 0x005ac550
    bool StartFileBased(CXStr file);                            // 0x005ad3c0

    CParseTokXML*      Tokenizer;                               // +0x00 the tokenizer (StartFileBased allocates it; Accept reads through it)
    bool               HasError;                                // +0x04 set by SetError; Accept tests it
    CXStr              ErrorMsg;                                // +0x08 the error message (SetError)
    ArrayClass2<CXStr> Unknown0C;                               // +0x0C unknown: only the dtor touches it; no reader found
    CXStr              CurFile;                                 // +0x28 the current file (GetCurFile returns it)
};                                                              // 0x2C bytes

#endif // CPARSETOKENSXML_H
