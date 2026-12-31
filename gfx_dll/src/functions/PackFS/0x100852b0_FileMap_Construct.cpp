// The same code as eqgame 0x00567d80 (functions/SharedPointer/0x00567d80_copyKeyValue.cpp).
// 0x100852b0 _FileMap_Construct: std::_Construct, a copy of a key and value (the VC6 library; copyKeyValue here before), for _FileMap,
// the map of the files in a pack.
extern "C" void __cdecl _FileMap_Construct(int* dest, int* src)   // 0x100852b0
{
    if (dest != 0) {
        dest[0] = src[0];   // the key
        dest[1] = src[1];   // the value, a _PackFileKey: tag, offset, size
        dest[2] = src[2];
        dest[3] = src[3];
    }
}
