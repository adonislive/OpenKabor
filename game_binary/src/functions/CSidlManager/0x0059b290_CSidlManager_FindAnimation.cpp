// CSidlManager::FindAnimation(CXStr) (0x0059b290) -- the animation by name
// (MMOBUGS EQClasses.h:3977 and Mac: FindAnimation(CXStr) const)
#include "CSidlManager.h"
#pragma optimize("t", on)

CTextureAnimation* CSidlManager::FindAnimation(CXStr name) const   // 0x0059b290
{
    return (CTextureAnimation*)FindObject((const ArrayClass<void*>*)&Animations, AnimationNames, name);   // 0x0059b520
}
