// CSidlManager::FindFrameDraw(unsigned int) (0x0059b320) -- the frame draw by XML id
// (MMOBUGS EQClasses.h:3975 and Mac: FindFrameDraw(unsigned int) const)
#pragma optimize("t", on)
#include "CSidlManager.h"

CTAFrameDraw* CSidlManager::FindFrameDraw(unsigned int id) const   // 0x0059b320
{
    return (CTAFrameDraw*)FindObject((const ArrayClass<void*>*)&FrameDraws, FrameDrawNames, id);   // 0x0059b4a0
}
