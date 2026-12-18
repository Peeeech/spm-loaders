#include <common.h>
#include <spm/effdrv.h>
#include <spm/camdrv.h>

USING(spm::effdrv::EffEntry)
USING(spm::camdrv::CameraId)

CPP_WRAPPER(spm::eff_miss_star)

EffEntry *effMissStarEntry(f32 x, f32 y, f32 z, int count, u32 p5, u32 p6);

void effMissStarMain(EffEntry *eff);

void effMissStarDisp(CameraId id, EffEntry *eff);

CPP_WRAPPER_END()
