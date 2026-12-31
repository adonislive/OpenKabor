// Util.h -- shared class header.
// No ctor found in its folder.
// Members: the folder's member-form definers (names from the labels, types from the definers; local string / rect
// stand-ins as CXStr / CXRect, other local pointers as void*). Not declared yet: ctors / dtors (the later ctor /
// dtor step), overrides of base virtuals, members whose definers did not stay byte-identical on these types.
#ifndef UTIL_H
#define UTIL_H

#include "CXStr.h"
#include "CXRect.h"

class Util {
public:
    int isObjectInvalid();                                                    // 0x005566b9
    int IsVoiceRecognitionInitialized();                                      // 0x00558337
    int IsVoiceRecognitionActive();                                           // 0x0055833d
};

#endif // UTIL_H
