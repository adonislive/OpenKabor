#include "DllMain.h"

// 0x100252e0 -- the older entry: hands over to new_dll_main, which also wants the size of the record
extern "C" int __cdecl dll_main(int module, _EQLogin *record)
{
    return new_dll_main(module, record, sizeof(_EQLogin));
}
