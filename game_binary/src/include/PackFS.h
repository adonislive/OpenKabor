// PackFS.h -- shared class header.
// No ctor found in its folder.
// Members: the folder's member-form definers (names from the labels, types from the definers; local string / rect
// stand-ins as CXStr / CXRect, other local pointers as void*). Not declared yet: ctors / dtors (the later ctor /
// dtor step), overrides of base virtuals, members whose definers did not stay byte-identical on these types.
#ifndef PACKFS_H
#define PACKFS_H

#include "CXStr.h"
#include "CXRect.h"

class PackFS {
public:
    PackFS();   // 0x00564f30 the ctor (callers new it)
};

#endif // PACKFS_H
