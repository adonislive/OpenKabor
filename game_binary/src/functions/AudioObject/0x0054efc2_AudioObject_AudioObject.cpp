// 0x0054efc2 AudioObject::AudioObject
#include "AudioObject.h"   // on the header class (0x0054efc2)
// 0x0054efc2
AudioObject::AudioObject(SoundManager* manager)   // the compiler calls SoundObject() 0x0054ef7f and stores the vtable (0x005e8e00)
{
    Manager = manager;
    Asset = 0;
    PoolNumber = 0;
    Next = 0;
}
