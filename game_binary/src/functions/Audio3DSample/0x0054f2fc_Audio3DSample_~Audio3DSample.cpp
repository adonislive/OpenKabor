#include "EQ_ItemData.h"
#include "CTradeWnd.h"
#include "CItemDisplayWnd.h"
#include "CCharacterSelect.h"
#include "EQPlayer.h"
#include "EQMisc.h"

// 0x0054f2fc Audio3DSample::~Audio3DSample
extern "C" __declspec(dllimport) void __stdcall AIL_release_3D_sample_handle(int); // 0x005e3388 AIL_release_3D_sample_handle
#include "Audio3DSample.h"
// The compiler stores the vtable (0x005e8e48) and calls ~AudioObject 0x0054f004.
// 0x0054f2fc
Audio3DSample::~Audio3DSample()
{
    if (Handle) { AIL_release_3D_sample_handle(Handle); } // 0x005e3388
}
