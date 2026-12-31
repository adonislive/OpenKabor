// COMPILE_FLAGS: /O2
/* A constant that stands in front of CEmitterDef's vtable (0x100c7454), so it is the file's own and not a number in the code; the name is
   ours. function_map\data_names.csv gives its address. */

extern const float g_longestLife = 600.0f;   /* 0x100c7450: seconds; for an emitter that lasts longer CEmitterDef::CreateEmitter 0x10043840 gives 0 */
