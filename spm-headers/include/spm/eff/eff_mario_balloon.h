#include <common.h>
#include <spm/effdrv.h>
#include <spm/camdrv.h>

USING(spm::effdrv::EffEntry)
USING(spm::camdrv::CameraId)

CPP_WRAPPER(spm::eff_mario_balloon)

EffEntry *effMarioBalloonEntry(int variant, u32 p2);

void effMarioBalloonMain(EffEntry *eff);

void effMarioBalloonDisp(CameraId id, EffEntry *eff);

CPP_WRAPPER_END()
