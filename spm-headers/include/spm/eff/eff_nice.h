#include <common.h>
#include <spm/effdrv.h>
#include <spm/camdrv.h>

USING(spm::effdrv::EffEntry)
USING(spm::camdrv::CameraId)

CPP_WRAPPER(spm::eff_nice)

void effNiceGXSub(u32 p1);

void effNiceDispSub(CameraId p1, EffEntry *eff);

bool effNiceAsyncLoadText(u32 p1);

void effNiceGx(u32 p1);

EffEntry *effNiceEntry(f32 x, f32 y, f32 z, f32 p4, u32 p5);

void effNiceMain(EffEntry *eff);

void effNiceDisp(CameraId id, EffEntry *eff);

CPP_WRAPPER_END()
