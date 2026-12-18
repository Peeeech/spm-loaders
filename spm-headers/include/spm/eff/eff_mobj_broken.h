#include <common.h>
#include <spm/effdrv.h>
#include <spm/camdrv.h>

USING(spm::effdrv::EffEntry)
USING(spm::camdrv::CameraId)

CPP_WRAPPER(spm::eff_mobj_broken)

EffEntry *effMobjBrokenEntry(f32 x, f32 y, f32 z, int variant);

void effMobjBrokenMain(EffEntry *eff);

void effMobjBrokenDisp(CameraId id, EffEntry *eff);

CPP_WRAPPER_END()
