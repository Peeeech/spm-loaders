#include <common.h>
#include <spm/effdrv.h>
#include <spm/camdrv.h>
#include <wii/mtx.h>

USING(spm::effdrv::EffEntry)
USING(spm::camdrv::CameraId)
USING(wii::mtx::Vec3)

CPP_WRAPPER(spm::eff_kemuri_test)

typedef struct {

    /* 0x00 */ u32 variant;
    /* 0x04 */ Vec3 pos;
    /* 0x10 */ u8 unk_0x10[0x1C-0x10];
    /* 0x1C */ u32 CameraId;
    /* 0x20 */ u8 unk_0x20[0x3c-0x20];
    /* 0x3C */ f32 scale;
    /* 0x40 */ u8 unk_0x40[0x50-0x40];

} EffKemuriTest;

//SIZE_ASSERT(EffKemuriTest, 0x50)

char *effKemuriTestEntry(f32 x, f32 y, f32 z, f32 scale, u32 variant);

void effKemuriTestMain(EffEntry *eff);

void effKemuriTestDisp(CameraId p1, u32 p2);

void effKemuriTestSetCamId(EffEntry *eff, CameraId id);

void func_800c9788(EffEntry *eff);

void func_800c9798(EffEntry *eff);

void func_800c9860(EffEntry *eff, f32 p2, f32 p3, char p4);

CPP_WRAPPER_END()
