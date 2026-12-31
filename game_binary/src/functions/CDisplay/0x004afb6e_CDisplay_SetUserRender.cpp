// 0x004afb6e CDisplay_SetUserRender
#include "CDisplay.h"
#include "EQGfx_Dx8.h"   // t3dSetRenderContextUserDefinedRenderMethod



// 0x004afb6e
int CDisplay::SetUserRender(int renderMode)
{
    unsigned int common;

    if (renderMode == 0) {
        t3dSetRenderContextUserDefinedRenderMethod(RenderContext,0x80000000, 0);   // 0x007f9b98
        t3dSetRenderContextUserDefinedRenderMethod(RenderContext,0x80000001, 0x200557);   // 0x007f9b98
        t3dSetRenderContextUserDefinedRenderMethod(RenderContext,0x80000002, 0x20054b);   // 0x007f9b98
        t3dSetRenderContextUserDefinedRenderMethod(RenderContext,0x80000003, 0x57);   // 0x007f9b98
        t3dSetRenderContextUserDefinedRenderMethod(RenderContext,0x80000004, 0x4b);   // 0x007f9b98
        t3dSetRenderContextUserDefinedRenderMethod(RenderContext,0x80000005, 0x1280557);   // 0x007f9b98
        t3dSetRenderContextUserDefinedRenderMethod(RenderContext,0x80000006, 0x124054b);   // 0x007f9b98
        t3dSetRenderContextUserDefinedRenderMethod(RenderContext,0x80000007, 0x2005d7);   // 0x007f9b98
        t3dSetRenderContextUserDefinedRenderMethod(RenderContext,0x80000008, 0x5cb);   // 0x007f9b98
        t3dSetRenderContextUserDefinedRenderMethod(RenderContext,0x80000009, 0x1240557);   // 0x007f9b98
        t3dSetRenderContextUserDefinedRenderMethod(RenderContext,0x8000000a, 0x12c0557);   // 0x007f9b98
        t3dSetRenderContextUserDefinedRenderMethod(RenderContext,0x8000000b, 0x13b0557);   // 0x007f9b98
        t3dSetRenderContextUserDefinedRenderMethod(RenderContext,0x8000000c, 0x507);   // 0x007f9b98
        t3dSetRenderContextUserDefinedRenderMethod(RenderContext,0x8000000d, 0x40000407);   // 0x007f9b98
        t3dSetRenderContextUserDefinedRenderMethod(RenderContext,0x8000000e, 0x40000473);   // 0x007f9b98
        t3dSetRenderContextUserDefinedRenderMethod(RenderContext,0x8000000f, 0x41080407);   // 0x007f9b98
        t3dSetRenderContextUserDefinedRenderMethod(RenderContext,0x80000010, 0x411b0407);   // 0x007f9b98
        t3dSetRenderContextUserDefinedRenderMethod(RenderContext,0x80000011, 0x507);   // 0x007f9b98
        t3dSetRenderContextUserDefinedRenderMethod(RenderContext,0x80000012, 0x507);   // 0x007f9b98
        t3dSetRenderContextUserDefinedRenderMethod(RenderContext,0x80000013, 0x5d7);   // 0x007f9b98
        t3dSetRenderContextUserDefinedRenderMethod(RenderContext,0x80000014, 0x200473);   // 0x007f9b98
        t3dSetRenderContextUserDefinedRenderMethod(RenderContext,0x80000015, 0x200473);   // 0x007f9b98
        t3dSetRenderContextUserDefinedRenderMethod(RenderContext,0x80000016, 0x2004f3);   // 0x007f9b98
        t3dSetRenderContextUserDefinedRenderMethod(RenderContext,0x80000017, 0x11b0507);   // 0x007f9b98
        t3dSetRenderContextUserDefinedRenderMethod(RenderContext,0x80000018, 0x1080507);   // 0x007f9b98
        t3dSetRenderContextUserDefinedRenderMethod(RenderContext,0x80000019, 0x587);   // 0x007f9b98
        t3dSetRenderContextUserDefinedRenderMethod(RenderContext,0x8000001a, 0);   // 0x007f9b98
        t3dSetRenderContextUserDefinedRenderMethod(RenderContext,0x8000001e, 0);   // 0x007f9b98
        t3dSetRenderContextUserDefinedRenderMethod(RenderContext,0x8000001f, 0x40000557);   // 0x007f9b98
        t3dSetRenderContextUserDefinedRenderMethod(RenderContext,0x80000020, 0x4000054b);   // 0x007f9b98
        t3dSetRenderContextUserDefinedRenderMethod(RenderContext,0x80000021, 0x40000057);   // 0x007f9b98
        t3dSetRenderContextUserDefinedRenderMethod(RenderContext,0x80000022, 0x4000004b);   // 0x007f9b98
        t3dSetRenderContextUserDefinedRenderMethod(RenderContext,0x80000023, 0x41080557);   // 0x007f9b98
        t3dSetRenderContextUserDefinedRenderMethod(RenderContext,0x80000024, 0x4104054b);   // 0x007f9b98
        t3dSetRenderContextUserDefinedRenderMethod(RenderContext,0x80000025, 0x400005d7);   // 0x007f9b98
        t3dSetRenderContextUserDefinedRenderMethod(RenderContext,0x80000026, 0x400005cb);   // 0x007f9b98
        t3dSetRenderContextUserDefinedRenderMethod(RenderContext,0x80000027, 0x41040557);   // 0x007f9b98
        t3dSetRenderContextUserDefinedRenderMethod(RenderContext,0x80000028, 0x410c0557);   // 0x007f9b98
        t3dSetRenderContextUserDefinedRenderMethod(RenderContext,0x80000029, 0x411b0557);   // 0x007f9b98
    }
    else if (renderMode == 1) {
        common = 6;
        t3dSetRenderContextUserDefinedRenderMethod(RenderContext,0x80000000, common);   // 0x007f9b98
        t3dSetRenderContextUserDefinedRenderMethod(RenderContext,0x80000001, common);   // 0x007f9b98
        t3dSetRenderContextUserDefinedRenderMethod(RenderContext,0x80000002, common);   // 0x007f9b98
        t3dSetRenderContextUserDefinedRenderMethod(RenderContext,0x80000003, common);   // 0x007f9b98
        t3dSetRenderContextUserDefinedRenderMethod(RenderContext,0x80000004, common);   // 0x007f9b98
        t3dSetRenderContextUserDefinedRenderMethod(RenderContext,0x80000005, common);   // 0x007f9b98
        t3dSetRenderContextUserDefinedRenderMethod(RenderContext,0x80000006, common);   // 0x007f9b98
        t3dSetRenderContextUserDefinedRenderMethod(RenderContext,0x80000007, common);   // 0x007f9b98
        t3dSetRenderContextUserDefinedRenderMethod(RenderContext,0x80000008, common);   // 0x007f9b98
        t3dSetRenderContextUserDefinedRenderMethod(RenderContext,0x80000009, common);   // 0x007f9b98
        t3dSetRenderContextUserDefinedRenderMethod(RenderContext,0x8000000a, common);   // 0x007f9b98
        t3dSetRenderContextUserDefinedRenderMethod(RenderContext,0x8000000b, common);   // 0x007f9b98
        t3dSetRenderContextUserDefinedRenderMethod(RenderContext,0x8000000c, common);   // 0x007f9b98
        t3dSetRenderContextUserDefinedRenderMethod(RenderContext,0x8000000d, 0x40000407);   // 0x007f9b98
        t3dSetRenderContextUserDefinedRenderMethod(RenderContext,0x8000000e, 0x40000473);   // 0x007f9b98
        t3dSetRenderContextUserDefinedRenderMethod(RenderContext,0x8000000f, 0x41080407);   // 0x007f9b98
        t3dSetRenderContextUserDefinedRenderMethod(RenderContext,0x80000010, 0x411b0407);   // 0x007f9b98
        t3dSetRenderContextUserDefinedRenderMethod(RenderContext,0x80000011, 0x507);   // 0x007f9b98
        t3dSetRenderContextUserDefinedRenderMethod(RenderContext,0x80000012, common);   // 0x007f9b98
        t3dSetRenderContextUserDefinedRenderMethod(RenderContext,0x80000013, 0x2005d3);   // 0x007f9b98
        t3dSetRenderContextUserDefinedRenderMethod(RenderContext,0x80000014, 0x200473);   // 0x007f9b98
        t3dSetRenderContextUserDefinedRenderMethod(RenderContext,0x80000015, 0x200473);   // 0x007f9b98
        t3dSetRenderContextUserDefinedRenderMethod(RenderContext,0x80000016, 0x2004f3);   // 0x007f9b98
        t3dSetRenderContextUserDefinedRenderMethod(RenderContext,0x80000017, 0x11b0507);   // 0x007f9b98
        t3dSetRenderContextUserDefinedRenderMethod(RenderContext,0x80000018, 0x1080507);   // 0x007f9b98
        t3dSetRenderContextUserDefinedRenderMethod(RenderContext,0x80000019, 0x587);   // 0x007f9b98
        t3dSetRenderContextUserDefinedRenderMethod(RenderContext,0x8000001a, 0);   // 0x007f9b98
        t3dSetRenderContextUserDefinedRenderMethod(RenderContext,0x8000001e, common);   // 0x007f9b98
        t3dSetRenderContextUserDefinedRenderMethod(RenderContext,0x8000001f, common);   // 0x007f9b98
        t3dSetRenderContextUserDefinedRenderMethod(RenderContext,0x80000020, common);   // 0x007f9b98
        t3dSetRenderContextUserDefinedRenderMethod(RenderContext,0x80000021, common);   // 0x007f9b98
        t3dSetRenderContextUserDefinedRenderMethod(RenderContext,0x80000022, common);   // 0x007f9b98
        t3dSetRenderContextUserDefinedRenderMethod(RenderContext,0x80000023, common);   // 0x007f9b98
        t3dSetRenderContextUserDefinedRenderMethod(RenderContext,0x80000024, common);   // 0x007f9b98
        t3dSetRenderContextUserDefinedRenderMethod(RenderContext,0x80000025, common);   // 0x007f9b98
        t3dSetRenderContextUserDefinedRenderMethod(RenderContext,0x80000026, common);   // 0x007f9b98
        t3dSetRenderContextUserDefinedRenderMethod(RenderContext,0x80000027, common);   // 0x007f9b98
        t3dSetRenderContextUserDefinedRenderMethod(RenderContext,0x80000028, common);   // 0x007f9b98
        t3dSetRenderContextUserDefinedRenderMethod(RenderContext,0x80000029, common);   // 0x007f9b98
    }
    else {
        common = 0x200053;
        t3dSetRenderContextUserDefinedRenderMethod(RenderContext,0x80000000, common);   // 0x007f9b98
        t3dSetRenderContextUserDefinedRenderMethod(RenderContext,0x80000001, common);   // 0x007f9b98
        t3dSetRenderContextUserDefinedRenderMethod(RenderContext,0x80000002, common);   // 0x007f9b98
        t3dSetRenderContextUserDefinedRenderMethod(RenderContext,0x80000003, common);   // 0x007f9b98
        t3dSetRenderContextUserDefinedRenderMethod(RenderContext,0x80000004, common);   // 0x007f9b98
        t3dSetRenderContextUserDefinedRenderMethod(RenderContext,0x80000005, common);   // 0x007f9b98
        t3dSetRenderContextUserDefinedRenderMethod(RenderContext,0x80000006, common);   // 0x007f9b98
        t3dSetRenderContextUserDefinedRenderMethod(RenderContext,0x80000007, common);   // 0x007f9b98
        t3dSetRenderContextUserDefinedRenderMethod(RenderContext,0x80000008, common);   // 0x007f9b98
        t3dSetRenderContextUserDefinedRenderMethod(RenderContext,0x80000009, common);   // 0x007f9b98
        t3dSetRenderContextUserDefinedRenderMethod(RenderContext,0x8000000a, common);   // 0x007f9b98
        t3dSetRenderContextUserDefinedRenderMethod(RenderContext,0x8000000b, common);   // 0x007f9b98
        t3dSetRenderContextUserDefinedRenderMethod(RenderContext,0x8000000c, common);   // 0x007f9b98
        t3dSetRenderContextUserDefinedRenderMethod(RenderContext,0x8000000d, 0x40000407);   // 0x007f9b98
        t3dSetRenderContextUserDefinedRenderMethod(RenderContext,0x8000000e, 0x40000073);   // 0x007f9b98
        t3dSetRenderContextUserDefinedRenderMethod(RenderContext,0x8000000f, 0x41080407);   // 0x007f9b98
        t3dSetRenderContextUserDefinedRenderMethod(RenderContext,0x80000010, 0x411b0407);   // 0x007f9b98
        t3dSetRenderContextUserDefinedRenderMethod(RenderContext,0x80000011, 0x507);   // 0x007f9b98
        t3dSetRenderContextUserDefinedRenderMethod(RenderContext,0x80000012, common);   // 0x007f9b98
        t3dSetRenderContextUserDefinedRenderMethod(RenderContext,0x80000013, common);   // 0x007f9b98
        t3dSetRenderContextUserDefinedRenderMethod(RenderContext,0x80000014, common);   // 0x007f9b98
        t3dSetRenderContextUserDefinedRenderMethod(RenderContext,0x80000015, common);   // 0x007f9b98
        t3dSetRenderContextUserDefinedRenderMethod(RenderContext,0x80000016, common);   // 0x007f9b98
        t3dSetRenderContextUserDefinedRenderMethod(RenderContext,0x80000017, 0x11b0507);   // 0x007f9b98
        t3dSetRenderContextUserDefinedRenderMethod(RenderContext,0x80000018, 0x1080507);   // 0x007f9b98
        t3dSetRenderContextUserDefinedRenderMethod(RenderContext,0x80000019, 0x587);   // 0x007f9b98
        t3dSetRenderContextUserDefinedRenderMethod(RenderContext,0x8000001a, 0);   // 0x007f9b98
        t3dSetRenderContextUserDefinedRenderMethod(RenderContext,0x8000001e, common);   // 0x007f9b98
        t3dSetRenderContextUserDefinedRenderMethod(RenderContext,0x8000001f, common);   // 0x007f9b98
        t3dSetRenderContextUserDefinedRenderMethod(RenderContext,0x80000020, common);   // 0x007f9b98
        t3dSetRenderContextUserDefinedRenderMethod(RenderContext,0x80000021, common);   // 0x007f9b98
        t3dSetRenderContextUserDefinedRenderMethod(RenderContext,0x80000022, common);   // 0x007f9b98
        t3dSetRenderContextUserDefinedRenderMethod(RenderContext,0x80000023, common);   // 0x007f9b98
        t3dSetRenderContextUserDefinedRenderMethod(RenderContext,0x80000024, common);   // 0x007f9b98
        t3dSetRenderContextUserDefinedRenderMethod(RenderContext,0x80000025, common);   // 0x007f9b98
        t3dSetRenderContextUserDefinedRenderMethod(RenderContext,0x80000026, common);   // 0x007f9b98
        t3dSetRenderContextUserDefinedRenderMethod(RenderContext,0x80000027, common);   // 0x007f9b98
        t3dSetRenderContextUserDefinedRenderMethod(RenderContext,0x80000028, common);   // 0x007f9b98
        t3dSetRenderContextUserDefinedRenderMethod(RenderContext,0x80000029, common);   // 0x007f9b98
    }
    return 0;
}
