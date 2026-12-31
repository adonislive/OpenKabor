struct initializeStructToZero_t { public: initializeStructToZero_t(); };   // definer's constructor (??0initializeStructToZero_t@@QAE@XZ)

// 0x004195a0 DrawHandler_DynamicInitializer
#include "EQMisc.h"   // g_DrawHandler
class CEQSuiteTextureLoader; extern "C" CEQSuiteTextureLoader g_0x00630398;

extern "C" void __cdecl DrawHandler_DynamicInitializer() {   // 0x004195a0
    ((initializeStructToZero_t*)&g_DrawHandler)->initializeStructToZero_t::initializeStructToZero_t(); // 0x00630398; 0x00419ca4
}
