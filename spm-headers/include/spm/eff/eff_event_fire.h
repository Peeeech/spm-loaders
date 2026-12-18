#include <common.h>
#include <spm/effdrv.h>
#include <spm/camdrv.h>

USING(spm::effdrv::EffEntry)
USING(spm::camdrv::CameraId)

CPP_WRAPPER(spm::eff_event_fire)

EffEntry *effEventFire2Entry(f32 x, f32 y, f32 z, f32 p4, u32 p5);

void effEventFire2SetPos(f32 x, f32 y, f32 z, EffEntry *eff);

void effEventFire2GetPos(EffEntry *eff, f32 x, f32 y, f32 z);

void effEventFire2SetScale(f32 scale, EffEntry *eff);

void effEventFire2Main(EffEntry *eff);

void effEventFire2Disp(CameraId id, EffEntry *eff);

CPP_WRAPPER_END()
