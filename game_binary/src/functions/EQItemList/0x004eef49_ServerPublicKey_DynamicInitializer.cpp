struct WndObj_wo { public: WndObj_wo(); };   // definer's constructor (??0WndObj_wo@@QAE@XZ)

// 0x004eef49 ServerPublicKey_DynamicInitializer (the label and the file said InitializeUIWindowSystem)
struct Fwd_0x004eef49 {
};

extern "C" Fwd_0x004eef49 g_ServerPublicKey;   // 0x007870b0

extern "C" void __cdecl ServerPublicKey_DynamicInitializer() {   // 0x004eef49
    ((WndObj_wo*)(&g_ServerPublicKey))->WndObj_wo::WndObj_wo(); // 0x007870b0; 0x004eef9e
}
