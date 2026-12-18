#include <common.h>
#include <spm/camdrv.h>
#include <spm/effdrv.h>
#include <wii/mtx.h>
#include <wii/gx.h>

USING(spm::effdrv::EffEntry)
USING(spm::camdrv::CameraId)
USING(wii::mtx::Vec3)
USING(wii::gx::GXColor)

CPP_WRAPPER(spm::eff_fire)

typedef struct
{
/* 0x00 */ s32 type;
/* 0x04 */ Vec3 pos;
/* 0x10 */ GXColor color; // idk man it's probably an rgba field
/* 0x14 */ s32 duration;
/* 0x18 */ u8 unknown_0x18[0x50 - 0x18];
} EffFire;
SIZE_ASSERT(EffFire, 0x50)

EffEntry * effFireEntry(f32 x, f32 y, f32 z, f32 scale, s32 type, s32 duration);
void effFireMain(EffEntry *eff);
void effFireDisp(CameraId p1, EffEntry *eff);
void effFireDisp_Offscreen(u32 unk, EffEntry *eff);

CPP_WRAPPER_END()
