// EQBBoard_data.cpp -- EQBBoard's data, each datum defined once under the exact name its callers spell.
// Placement at the address is a link step.
// .rdata constants a caller declared without const: the caller now declares extern const T g, so
// its name is ?g@@3<T>B; extern const gives the definition external linkage and puts it in .rdata; the value is the binary's.
__declspec(selectany) extern const float g_0x005e7814 = 80.0f;   // 0x005e7814 .rdata (bytes 0000a042); ?g_0x005e7814@@3MB; shared by 0x0049bf8c, 0x0049c251, 0x0049c2ed (callers were extern float)
// Zero-filled names the earlier groups held back: C++ type from the decoration; a C name carries no type,
// so its largest declared builtin type is used, any pointer (also function pointers) as void*.
extern "C" {  }   // 0x007f9ad4 .data zero-fill; _g_0x007f9ad4; from 0x0049c251, 0x0049c2ed, 0x0049c341, 0x0049c388 ... (callers declare: FNPTR; FnPtr_AUD; int; t3d_set_actor_user_data_t)
#pragma bss_seg(".datz$007f9ad4")
extern "C" { void* g_0x007f9ad4; }   // 0x007f9ad4 zero-fill: placed by its section name
#pragma bss_seg()
// Data placement (holefill.py): eqgame data no definition of ours covered, placed by name
extern "C" { __declspec(selectany) char string_RaidLeader[12] = "Raid Leader"; }   // 0x00602324 .data, 12 B no definition of ours covered (after ?g_0x0060231c@@3PADA); typed (text; the 1 address-like word was text)
