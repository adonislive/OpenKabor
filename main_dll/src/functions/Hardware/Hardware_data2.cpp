// COMPILE_FLAGS: /O2
// Hardware: the names of the processors' makers; the texts follow in the DLL.
#include "Hardware.h"

wchar_t *cpuMakerText = L"INTEL";       // 0x100595fc (our name): for an AMD processor the next one is copied over it. Nothing reads it
wchar_t *cpuMakerTextAMD = L" AMD ";    // 0x10059600 (our name)
