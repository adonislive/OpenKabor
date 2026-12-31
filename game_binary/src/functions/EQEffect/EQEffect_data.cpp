// EQEffect_data.cpp -- EQEffect's data, each datum defined once under the exact name its callers spell.
// Placement at the address is a link step.
// Special data names: typed globals / a class static / C names the callers spell, defined once each.
extern "C" {  }   // 0x006f0748 .bss zero-fill; _g_stream; from 0x004dbc8c
#pragma bss_seg(".datz$006f0748")
extern "C" { char g_stream[56]; }   // 0x006f0748 zero-fill: placed by its section name
#pragma bss_seg()
