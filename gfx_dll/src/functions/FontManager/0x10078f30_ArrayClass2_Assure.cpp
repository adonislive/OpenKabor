/* 0x10078f30 ArrayClass2<ArrayClass2<bool> >::Assure: makes room for count elements; the body is in ArrayClass2.h. */
// COMPILE_FLAGS: /O2
#define ARRAYCLASS2_WRITTEN_OUT_HERE    /* see FontManager.h */
#include "FontManager.h"

/* The pointer makes the compiler write the function out here; the linker drops the pointer. */
__declspec(selectany) void (ArrayClass2<ArrayClass2<bool> >::*g_writeOut_ArrayClass2_ArrayClass2_bool_Assure)(int)
    = &ArrayClass2<ArrayClass2<bool> >::Assure;
