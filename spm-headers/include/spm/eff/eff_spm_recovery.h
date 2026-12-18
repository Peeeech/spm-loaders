#pragma once

#include <common.h>
#include <spm/effdrv.h>
#include <spm/camdrv.h>
#include <wii/mtx.h>

USING(spm::effdrv::EffEntry)
USING(spm::camdrv::CameraId)
USING(wii::mtx::Mtx34)

CPP_WRAPPER(spm::eff_spm_recovery)

/* effSpmRecoveryEntry
    EffEntry * effSpmRecoveryEntry(f32 x, f32 y, f32 z, int hp);

    XYZ - spawn position of the effect
    hp - amount of HP the effect heals, shown as a number in the effect's animation.

    */
EffEntry * effSpmRecoveryEntry(f32 x, f32 y, f32 z, int hp);

void effSpmRecoverySetTargetMario(EffEntry *eff);

void effSpmRecoverySetTargetNPC(EffEntry *eff);

EffEntry *effSpmRecoverySubAEntry(spm::effdrv::EffTarget_Mario *p1, u32 p2);
EffEntry *effSpmRecoverySubBEntry(f32 *p1, u32 p2);
EffEntry *effSpmRecoverySubDEEntry(f32 p1, u32 *p2);
void effSpmRecoveryMain();
void effSpmRecoverySubAMain(EffEntry *p1);
void effSpmRecoverySubCMain(EffEntry *p1);
void effSpmRecoverySubBMain(EffEntry *p1);
void effSpmRecoverySubDEMain(EffEntry *p1);

void func_800928f8(u32 p1, Mtx34 p2, u32 p3);

void effSpmRecoverySubADisp(CameraId p1, u32 p2);
void effSpmRecoverySubCDisp(CameraId p1, u32 p2);
void effSpmRecoverySubBDisp(CameraId p1, u32 p2);
void effSpmRecoverySubDEDisp(CameraId p1, u32 p2);

CPP_WRAPPER_END()
