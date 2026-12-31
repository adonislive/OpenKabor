// CSidlManager::FindAnimation(unsigned int) (0x0059b270) -- the animation by XML id
// (MMOBUGS EQClasses.h:3978 and Mac: FindAnimation(unsigned int) const)
#pragma optimize("t", on)
#include "CSidlManager.h"

CTextureAnimation* CSidlManager::FindAnimation(unsigned int id) const   // 0x0059b270
{
    return (CTextureAnimation*)FindObject((const ArrayClass<void*>*)&Animations, AnimationNames, id);   // 0x0059b4a0
}
