#pragma once

#include <common.h>
#include <spm/effdrv.h>

CPP_WRAPPER(spm::eff_stage_start)

USING(spm::effdrv::EffEntry)

typedef struct EffStageStartWork
{
    /* 0x00 */ u8 unknown_0x00[0x04 - 0x00];

    /* 0x04 */ s32 numFrames;
    /* 0x08 */ s32 chapter;
    /* 0x0C */ s32 level;

    /* 0x10 */ u32 handle1;
    /* 0x14 */ u32 handle2;
    /* 0x18 */ u32 handle3;
    /* 0x1C */ u32 handle4;
    /* 0x20 */ u32 handle5;

    /* 0x24 */ u8 unknown_0x24[0x28 - 0x24];

    /* 0x28 */ s32 state;

    /* 0x2C */ u8 field_0x2c;
    /* 0x2D */ u8 unknown_0x2d[0x30 - 0x2D];

    /* 0x30 */ f32 field_0x30;

    /* 0x34 */ s32 softDeleteState;
} EffStageStartWork;
SIZE_ASSERT(EffStageStartWork, 0x38);

void effStageStartMain(EffEntry * effEntry);

CPP_WRAPPER_END()
