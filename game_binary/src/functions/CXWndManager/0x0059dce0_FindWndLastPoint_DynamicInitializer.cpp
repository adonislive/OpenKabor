extern int g_FindWndLastPointX; // 0x00809dd0; the x of the last point FindWnd 0x005a0530 searched (its cache)
extern int g_FindWndLastPointY; // 0x00809dd4; the y of the last point FindWnd 0x005a0530 searched (its cache)

// 0x0059dce0 FindWndLastPoint_DynamicInitializer: zeroes FindWnd 0x005a0530's last-point cache (g_FindWndLastPointX / Y)
#pragma optimize("t", on)
extern "C" void __cdecl FindWndLastPoint_DynamicInitializer() {   // 0x0059dce0
    int zero = 0;
    g_FindWndLastPointX = zero;   // 0x00809dd0
    g_FindWndLastPointY = zero;   // 0x00809dd4
}
#pragma optimize("", on)
