// 0x1002a880 SharedString::SharedString(const SharedString&): shares other's characters, without copying them, and takes its tag.
#include "SharedString.h"

SharedString::SharedString(const SharedString& other)   // 0x1002a880
    : m_pfs(other.m_pfs), tag(other.tag)
{
}
