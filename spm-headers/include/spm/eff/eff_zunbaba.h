#pragma once

#include <common.h>
#include <spm/effdrv.h>
#include <spm/camdrv.h>

USING(spm::effdrv::EffEntry)
USING(spm::camdrv::CameraId)

CPP_WRAPPER(spm::eff_zunbaba)

EffEntry *effZunbabaEntry(f32 x, f32 y, f32 z, f32 scale, u32 variant);
void effZunbabaMain(EffEntry *eff);

void effZunbabaDisp(CameraId p1, u32 p2);

EffEntry *func_800c1838(f32 p1, f32 p2, f32 p3, f32 p4);

/* something relating effSetTargetNPC*/
void func_800c1938(u32 p1, u32 p2, u32 p3);
void func_800c1944(EffEntry *eff);
void func_800c1a48(CameraId p1, u32 p2);

CPP_WRAPPER_END()
