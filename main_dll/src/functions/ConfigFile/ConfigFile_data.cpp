// COMPILE_FLAGS: /O2
// ConfigFile: the zero-filled variable at 0x101e8934. The section name gives it its address; "= 0" would put it elsewhere. What it is for: the
// module's header.
#include "ConfigFile.h"

#pragma bss_seg(".datz$101e8934")
ConfigFile *configFile;                 // 0x101e8934 (our name): the reader of eqfecfg.cfg, for getConfigFileReader
#pragma bss_seg()
