#pragma once

#include <common.h>
#include <spm/effdrv.h>
#include <spm/camdrv.h>
#include <wii/mtx.h>

USING(spm::effdrv::EffEntry)
USING(spm::camdrv::CameraId)

CPP_WRAPPER(spm::eff_fuki_statui)

EffEntry *effFukiStatuiEntry(f32 x, f32 y, f32 z, u32 curseType);
void effFukiStatuiSetPos(f32 x, f32 y, f32 z, EffEntry *eff);
void effFukiStatuiMain(EffEntry *eff);
void effFukiStatuiDisp(CameraId p1, u32 p2);

CPP_WRAPPER_END()
