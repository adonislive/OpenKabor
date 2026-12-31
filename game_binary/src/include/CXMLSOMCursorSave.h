// CXMLSOMCursorSave.h -- shared class header.
// Saves a document's cursor stack and restores it when it goes out of scope (Mac: CXMLSOMCursorSave(CXMLSOMDocumentBase&),
// ~CXMLSOMCursorSave() = ArrayClass2<CXMLSOMCursor>::operator= back into the document, then the saved copy's Reset), and
// the walker over a node's children (Mac / MMOBUGS CXMLSOMCursorTraverseChildren: CursorPush in the ctor, CursorPop in the
// dtor when the push succeeded, Cursor() = the document's cursor). Members from MMOBUGS (EQClasses.h) and the Mac.
#ifndef CXMLSOMCURSORSAVE_H
#define CXMLSOMCURSORSAVE_H

#include "ArrayClass2.h"
#include "CXMLSOMCursor.h"

class CXMLSOMDocumentBase;

class CXMLSOMCursorSave {
public:
    ~CXMLSOMCursorSave();                                       // 0x0058c480

    CXMLSOMDocumentBase*       Document;                        // +0x00 the document (the dtor restores into its cursor stack)
    ArrayClass2<CXMLSOMCursor> SavedStack;                      // +0x04 the saved cursor stack, copied back by the dtor (layout from GetValue 0x0058c700's inlined ctor)
};

class CXMLSOMCursorTraverseChildren {
public:
    ~CXMLSOMCursorTraverseChildren();                           // 0x0058e4b0
    CXMLSOMCursor& Cursor();                                    // 0x0058e760

    bool                 Pushed;                                // +0x00 CursorPush succeeded (the dtor pops only then)
    bool                 AtFirstChild;                          // +0x01 the first child is not yet visited
                                                                //       sets it; XMLMerge 0x0058e4c0, ValidateDataElements 0x00590b60)
    CXMLSOMDocumentBase* Document;                              // +0x04 the document (Cursor() goes through it)
};

#endif // CXMLSOMCURSORSAVE_H
