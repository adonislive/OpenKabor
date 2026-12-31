
// 0x0054efb2 SoundObject::Release
#include "SoundObject.h"
void SoundObject::Release()   // 0x0054efb2
{ RefCount--; if (RefCount == 0) delete this; }   // the scalar deleting destructor (vtable slot 0)
