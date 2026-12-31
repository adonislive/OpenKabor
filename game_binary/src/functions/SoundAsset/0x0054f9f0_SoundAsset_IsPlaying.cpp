
// 0x0054f9f0 SoundAsset::IsPlaying (Mac, PPC, MMOBUGS; our earlier name IsSoundAssetPlaying)
#include "SoundAsset.h"
bool SoundAsset::IsPlaying()   // 0x0054f9f0
{ return Instances != 0; }
