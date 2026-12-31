// CXMLSOMNodePtr.h -- shared class header.
// The reference-counted pointer to a CXMLSOMNode (XMLSOMDocumentBase.o on the Mac). Members and types from MMOBUGS
// (EQClasses.h) and the Mac / PPC symbols; one 4-byte field (the node; its count is at node+0x4C, as the Mac's
// ~CXMLSOMNodePtr). MMOBUGS marks Assure protected: it is public here because today's callers call it explicitly where
// the original inlined operator-> (a protected member would not compile there).
#ifndef CXMLSOMNODEPTR_H
#define CXMLSOMNODEPTR_H

class CXMLSOMNode;

class CXMLSOMNodePtr {
public:
    CXMLSOMNodePtr() : Node(0) {}                      // inline; its out-of-line copy 0x005922c0 is compiler-generated
                                                            // (the linker folded the CXMLSOMCursor / CKeyCXStrValueInt32 ctors onto it)
    ~CXMLSOMNodePtr();                                      // 0x004023b4
    CXMLSOMNodePtr& operator=(const CXMLSOMNodePtr& other); // 0x0058b990
    CXMLSOMNode* operator->() const;                        // 0x0058bbc0
    void Assure() const;                                    // 0x0058b250 (protected in MMOBUGS)

    CXMLSOMNode* Node;                                      // +0x00 the node
};                                                          // 0x04 bytes

#endif // CXMLSOMNODEPTR_H
