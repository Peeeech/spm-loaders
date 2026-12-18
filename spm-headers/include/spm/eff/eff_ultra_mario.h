#include <common.h>
#include <spm/effdrv.h>
#include <spm/camdrv.h>

USING(spm::effdrv::EffEntry)
USING(spm::camdrv::CameraId)
USING(spm::effdrv::effColorType)

CPP_WRAPPER(spm::eff_ultra_mario)

EffEntry *effUltraMarioEntry(f32 x, f32 y, f32 z, int variant);

void effUltraMarioMain(EffEntry *eff);

void effUltraMarioDisp(CameraId id, EffEntry *eff);

bool effUltraMarioIsDone(EffEntry *eff);

EffEntry *effUltraMario2Entry(f32 x, f32 y, f32 z, u32 p4);

void effUltraMario2Main(EffEntry *eff);

void effUltraMario2Disp(CameraId id, EffEntry *eff);

CPP_WRAPPER_END()
