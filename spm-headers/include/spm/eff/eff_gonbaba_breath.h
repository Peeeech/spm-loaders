#include <common.h>
#include <spm/camdrv.h>
#include <spm/effdrv.h>
#include <wii/mtx.h>
#include <wii/gx.h>

CPP_WRAPPER(spm::eff_gonbaba_breath)

USING(spm::camdrv::CameraId)
USING(spm::effdrv::EffEntry)
USING (wii::mtx::Mtx34)
USING(wii::mtx::Vec3)

typedef struct {
    /* 0x00 */ s32 variant;
    /* 0x04 */ Vec3 pos;

    /* 0x10 */ f32 stepX_or_velX;
    /* 0x14 */ f32 stepZ_or_velZ;
    /* 0x18 */ f32 accel_unk; // was void*, but main treats nearby fields float-ish
    /* 0x1C */ s32 timer;

    /* 0x20 */ s32 colorFromR;
    /* 0x24 */ s32 colorFromG;
    /* 0x28 */ s32 colorFromB;
    /* 0x2C */ s32 colorToR;
    /* 0x30 */ s32 colorToG;
    /* 0x34 */ s32 colorToB;
    /* 0x38 */ s32 alpha;
    /* 0x3C */ f32 scale;

    /* 0x40 */ f32 alpha_unk; // unsure; sometimes accessed strangely
    /* 0x44 */ f32 growth_or_spinA;
    /* 0x48 */ s16 delay;
    /* 0x4A */ s16 substate;

    /* 0x4C */ spm::effdrv::EffEntry* linkedEntry;

    /* 0x50 */ f32 spinAngle;
    /* 0x54 */ f32 spinSpeed;
} EffGonbabaBreath;
SIZE_ASSERT(EffGonbabaBreath, 0x58);


void effGonbabaBreathSubInit(EffGonbabaBreath *effWork, u32 i, int variant);

EffEntry * effGonbabaBreathEntry(f32 x, f32 y, f32 z, f32 scale, s32 type, s32 duration);

void effGonbabaBreathMain(EffEntry* eff);

void effGonbabaBreathDisp(CameraId p1, EffEntry *eff);

void effGonbabaBreathSubDelete(EffEntry *p1, int variant);

void effGonbabaBreathGetFront(EffEntry *eff, Vec3 *outVec3);

void effGonbabaBreathGetMtx(EffEntry *eff, Mtx34 *outMtx);

f32 effGonbabaBreathGetSubMtx(EffEntry *eff, int index, Mtx34 *baseMtx, Mtx34 *outMtx);

CPP_WRAPPER_END()