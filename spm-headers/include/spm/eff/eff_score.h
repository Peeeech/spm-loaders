#include <common.h>
#include <spm/effdrv.h>
#include <spm/camdrv.h>

USING(spm::effdrv::EffEntry)
USING(spm::camdrv::CameraId)

CPP_WRAPPER(spm::eff_score)

EffEntry *effScoreEntry(f32 x, f32 y, f32 z, u32 p4, int xp, int multiplier);

void effScoreMain(EffEntry *eff);

void effScoreDisp(CameraId id, EffEntry *eff);

CPP_WRAPPER_END()
