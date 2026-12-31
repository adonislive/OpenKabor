struct Container_004eef69 { public: ~Container_004eef69(); };   // definer's destructor (??1Container_004eef69@@QAE@XZ)
extern "C" char g_ServerPublicKey[];   // 0x007870b0
// 0x004eef5f ServerPublicKey_AtexitDestructor (the label said thiscall thunk, the file thiscall_thunk)
void ServerPublicKey_AtexitDestructor() { ((Container_004eef69*)((g_ServerPublicKey)))->Container_004eef69::~Container_004eef69(); }   // 0x004eef5f; 0x007870b0
