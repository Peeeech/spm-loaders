#include <common.h>
#include <spm/effdrv.h>
#include <spm/camdrv.h>

USING(spm::effdrv::EffEntry)
USING(spm::camdrv::CameraId)

CPP_WRAPPER(spm::eff_small_star_n64)

EffEntry *effSmallStarEntry(f32, f32, f32, f32, f32, f32, s32, s32);

void effSmallStarMain(EffEntry *eff);

void effSmallStarDisp(CameraId p1, EffEntry *eff);

CPP_WRAPPER_END()
