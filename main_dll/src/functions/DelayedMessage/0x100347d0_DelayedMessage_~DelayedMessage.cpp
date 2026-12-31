#include "DelayedMessage.h"

// 0x100347d0 -- the destructor: does nothing
// 0x100347b0, the deleting destructor, is made by the compiler in this file
DelayedMessage::~DelayedMessage()
{
}
