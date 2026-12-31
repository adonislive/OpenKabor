// CXMLSOMParser.h -- shared class header.
// The XML parser (XMLParse.o on the Mac): a CParseTokensXML that builds a CXMLSOMDocumentBase through its cursor.
// Members, types and access (the Parse* steps are protected) from MMOBUGS (EQClasses.h) and the Mac. Layout: the base
// (0x30 bytes), then the document at +0x30 (the parsers' views).
// Also the free XMLRead(CXStr, CXMLSOMDocumentBase&) of the same original file (#46: a folder's free functions in its
// header).
#ifndef CXMLSOMPARSER_H
#define CXMLSOMPARSER_H

#include "CXStr.h"
#include "CParseTokensXML.h"

class CXMLSOMDocumentBase;

class CXMLSOMParser : public CParseTokensXML {
public:
    CXMLSOMParser(CXMLSOMDocumentBase& doc)                     // inline (XMLRead 0x005ad890)
    {
        Document = &doc;
    }
    ~CXMLSOMParser() {}                                         // inline; its out-of-line copy 0x005ad770
    bool ParseFile(CXStr file);                                 // 0x005ad590
protected:
    bool ParseDocument();                                       // 0x005acec0
    bool ParseEndTag(CXStr name);                               // 0x005aca40
    bool ParseNameSpaceToken(CXStr& name);                      // 0x005ac7f0
    bool ParseNode();                                           // 0x005acd40
    bool ParseNodeList();                                       // 0x005acb30
    bool ParseProcess();                                        // 0x005ac610
    bool ParseStartTag(bool& closed);                           // 0x005ac860
public:
    CXStr                StartTagName;                          // +0x2C the start tag's name (ParseStartTag)
    CXMLSOMDocumentBase* Document;                              // +0x30 the document the parser builds
};

bool XMLRead(CXStr file, CXMLSOMDocumentBase& doc);             // 0x005ad890

#endif // CXMLSOMPARSER_H
