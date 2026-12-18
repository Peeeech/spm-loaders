#include <common.h>
#include <spm/effdrv.h>
#include <spm/camdrv.h>

USING(spm::effdrv::EffEntry)
USING(spm::camdrv::CameraId)
USING(spm::effdrv::effColorType)

CPP_WRAPPER(spm::eff_updown)

EffEntry *effUpdownEntry(f32 x, f32 y, f32 z, int type, f32 num, u32 p6);

void effUpdownMain(EffEntry *eff);

void effUpdownDrawQuad(f32 x, f32 y, f32 width, f32 height, f32 uMax, f32 vMax, effColorType col, u8 alpha);

void effUpdownDisp(CameraId id, EffEntry *eff);

CPP_WRAPPER_END()
