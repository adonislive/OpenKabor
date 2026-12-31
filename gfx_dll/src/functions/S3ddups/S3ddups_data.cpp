// COMPILE_FLAGS: /O2
/* The end node of the sets of locations and how many sets use it: static members of the compiler's tree, one of each for all sets of this
   type. The section names give them their addresses. */
#include "S3ddups.h"

struct ActorDupTree : ActorDupSet {    /* only for the name of the tree */
    typedef _Imp Tree;
};

/* The duplicate check's own two variables. In the original one file had all its functions and these were static there; the function files
   still need "static" for the same code, and the link takes the names from here. */
extern "C" {
#pragma bss_seg(".datz$102089ac")
ActorDupSet* pDupSet;                                       /* 0x102089ac: the locations so far; 0: duplicates stay */
#pragma bss_seg(".datz$102089b0")
int DupCount;                                               /* 0x102089b0: how many were left out */
}
#pragma bss_seg(".datz$102089b4")
size_t ActorDupTree::Tree::_Nilrefs;                        /* 0x102089b4 */
#pragma bss_seg(".datz$102089b8")
ActorDupTree::Tree::_Nodeptr ActorDupTree::Tree::_Nil;      /* 0x102089b8 */
#pragma bss_seg()
