// ArrayContainer.h -- shared class header.
// No ctor found in its folder.
// Members: the folder's member-form definers (names from the labels, types from the definers; local string / rect
// stand-ins as CXStr / CXRect, other local pointers as void*). Not declared yet: ctors / dtors (the later ctor /
// dtor step), overrides of base virtuals, members whose definers did not stay byte-identical on these types.
#ifndef ARRAYCONTAINER_H
#define ARRAYCONTAINER_H

#include "CXStr.h"
#include "CXRect.h"

class ArrayContainer {
public:
    int* getArrayElementAt(int);                                              // 0x00570610
    void addElementToArray(int, int*);                                        // 0x00570630
    void resizeArrayCapacity(unsigned int);                                   // 0x00589ca0 (really ArrayClass2<SHistoryElement>::Assure)
    char* GetHistoryEntryByIndex(int);                                        // 0x00589e30 (really ArrayClass2<SHistoryElement>::GetElementRefIdx)
    void* destroyStyledTextElement(unsigned int);                             // 0x00589e60
    void* copyStyledTextArray(void*);                                         // 0x00589f30 (really STextLine::operator=)
    void* destroyStyledTextElements(unsigned char);                           // 0x0058a020 (really STextLine's vector deleting destructor)
    void* cleanupStmlElement(unsigned int);                                   // 0x0058a080 (really STable's vector deleting destructor)
    void* destroyElementWithCleanup(unsigned char);                           // 0x0058a0e0 (really SHistoryElement's vector deleting destructor)
    void* cleanupStringObjectWithFlags(unsigned char);                        // 0x005930d0 (really CXMLSOMElement's vector deleting destructor)
};

#endif // ARRAYCONTAINER_H
