#include <common.h>
#include <spm/effdrv.h>
#include <spm/camdrv.h>

USING(spm::effdrv::EffEntry)
USING(spm::camdrv::CameraId)

CPP_WRAPPER(spm::eff_tamara)

EffEntry *effTamaraEntry(f32 x, f32 y, f32 z, f32 p4, u32 p5);

void effTamaraMain(EffEntry *eff);

void effTamaraDisp(CameraId id, EffEntry *eff);

CPP_WRAPPER_END()
