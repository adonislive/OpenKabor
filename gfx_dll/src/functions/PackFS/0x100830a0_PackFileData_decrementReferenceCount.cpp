// The same code as eqgame 0x00565790 (functions/PackFS/0x00565790_decrementReferenceCount.cpp).
// 0x100830a0 _PackFileData::decrementReferenceCount: gives the file name back, the one member that needs it.
#include "_PackFileData.h"

void _PackFileData::decrementReferenceCount()   // 0x100830a0
{
    if (fileName.m_pfs.shared) fileName.m_pfs.shared->decrementReferenceCount();
}
