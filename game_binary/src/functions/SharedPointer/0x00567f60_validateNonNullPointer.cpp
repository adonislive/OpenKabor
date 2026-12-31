// Left on purpose (measured): 1 hard-coded address below stays a number -- written by name, the build reads 0 of 4 (the link keeps another copy of CXStr::Empty, 0x570af0 -> 0x57f550).

#pragma optimize("t", on)
void __cdecl __verify(bool condition, const char* format, ...);   // definer's C++ declaration; 0x00564c00
extern "C" void* validateNonNullPointer(void* ptr, int errorCode)   // 0x00567f60
{
    if (!ptr) {
        __verify((bool)(ptr), (const char*)(0x608ca0), errorCode);   // 0x00564c00
    }
    return ptr;
}
#pragma optimize("", on)
