#include <common.h>
#include <spm/effdrv.h>
#include <spm/camdrv.h>

USING(spm::effdrv::EffEntry)
USING(spm::camdrv::CameraId)

CPP_WRAPPER(spm::eff_sheep)

EffEntry *effSheepEntry(f32 x, f32 y, f32 z, u32 p4);

void effSheepMain(EffEntry *eff);

void effSheepDisp(CameraId id, EffEntry *eff);

CPP_WRAPPER_END()
