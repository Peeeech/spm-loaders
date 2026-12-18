#pragma once

#include <common.h>
#include <spm/effdrv.h>
#include <spm/camdrv.h>
#include <wii/mtx.h>

USING(spm::effdrv::EffEntry)
USING(spm::camdrv::CameraId)

CPP_WRAPPER(spm::eff_fukidashi)

EffEntry *effFukidashiEntry(f32 p1, f32 p2, f32 p3, f32 p4, f32 p5, u32 p6, f32 p7, f32 p8, char *p9);
void effFukidashiMain(EffEntry *eff);
void effFukidashiDisp(CameraId p1, u32 p2);

CPP_WRAPPER_END()
