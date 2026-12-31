// HashMap.h -- shared class header.
// Its ctor is 0x00565f00 HashMap::HashMap (HashMap/0x00565f00_HashMap_HashMap.cpp).
// Members: the folder's member-form definers (names from the labels, types from the definers; local string / rect
// stand-ins as CXStr / CXRect, other local pointers as void*). Not declared yet: ctors / dtors (the later ctor /
// dtor step), overrides of base virtuals, members whose definers did not stay byte-identical on these types.
#ifndef HASHMAP_H
#define HASHMAP_H

#include "CXStr.h"
#include "CXRect.h"

class HashMap {
public:
    HashMap(char*, char*);   // 0x00565f00 the ctor (callers new it)
    int* insertNodeIntoRedBlackTree(int*, int, int*, unsigned int*);          // 0x00566eb0
};

#endif // HASHMAP_H
