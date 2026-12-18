#include <common.h>
#include <spm/effdrv.h>
#include <spm/camdrv.h>

USING(spm::effdrv::EffEntry)
USING(spm::camdrv::CameraId)

CPP_WRAPPER(spm::eff_counter)

EffEntry *effCounter(f32 x, f32 y, f32 z, f32 p4);

void effCounterMain(EffEntry *eff);

void effCounterDisp(CameraId id, EffEntry *eff);

CPP_WRAPPER_END()
