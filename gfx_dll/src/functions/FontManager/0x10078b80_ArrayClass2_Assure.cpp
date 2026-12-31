/* 0x10078b80 ArrayClass2<ArrayClass2<EAvailableLogFonts> >::Assure: makes room for count elements; the body is in ArrayClass2.h. */
// COMPILE_FLAGS: /O2
#define ARRAYCLASS2_WRITTEN_OUT_HERE    /* see FontManager.h */
#include "FontManager.h"

/* The pointer makes the compiler write the function out here; the linker drops the pointer. */
__declspec(selectany) void (ArrayClass2<ArrayClass2<EAvailableLogFonts> >::*g_writeOut_ArrayClass2_ArrayClass2_EAvailableLogFonts_Assure)(int)
    = &ArrayClass2<ArrayClass2<EAvailableLogFonts> >::Assure;
