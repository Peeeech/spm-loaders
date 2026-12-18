#include <common.h>
#include <spm/effdrv.h>
#include <spm/camdrv.h>

USING(spm::effdrv::EffEntry)
USING(spm::camdrv::CameraId)

CPP_WRAPPER(spm::eff_audience)

EffEntry *effAudienceEntry(f32 x, f32 y, f32 z, u32 p4, u32 p5);

void effAudienceMain(EffEntry *eff);

void effAudienceDisp(CameraId id, EffEntry *eff);

void effAudienceNextStage(EffEntry *eff, int stage);

CPP_WRAPPER_END()
