#pragma once

#include <common.h>
#include <spm/filemgr.h>
#include <wii/gx.h>
#include <wii/mtx.h>
#include <stdint.h>

CPP_WRAPPER(spm::eff_sub)

USING(spm::filemgr::FileEntry)
USING(wii::gx::GXColor)

typedef struct
{
/* 0x000 */ FileEntry * activeTplFile;
/* 0x004 */ FileEntry * activeDatFile;
/* 0x008 */ void * datBody;
/* 0x00C */ FileEntry * effdataTplFile;
/* 0x010 */ FileEntry * effdataDatFile;
/* 0x014 */ uint32_t effdataDatUnk;

/* 0x018 */ char* loadedEffectName;
/* 0x01C */ char* effectNameToLoad;
/* 0x020 */ FileEntry* effectTplFp;
/* 0x024 */ FileEntry* effectDatFp;
/* 0x028 */ uint32_t effectDatUnk;

    uint8_t unk_2C[0x78 - 0x2C];

/* 0x78 */ float dispBoundaryOriginX;
/* 0x7C */ float dispBoundaryOriginZ;
/* 0x80 */ float dispBoundaryWidthX;
/* 0x84 */ float dispBoundaryWidthZ;

    uint8_t unk_88[0xA4 - 0x88];

/* 0xA4 */ int frameCount;

    uint8_t unk_A8[0xD4 - 0xA8];

/* 0xD4 */ void* texBufferSp;

    uint8_t unk_D8[0xE0 - 0xD8];

/* 0xE0 */ bool overrideEffColor;
/* 0xE1 */ GXColor overrideEffColMask1;
/* 0xE5 */ GXColor overrideEffColMask2;

    uint8_t unk_E1[0xEC - 0xE9];

/* 0xEC */ uint32_t specularUnk;
/* 0xF0 */ uint32_t indtextureUnk;
/* 0xF4 */ uint32_t indTexture1Unk;
/* 0xF8 */ uint32_t indTexture2Unk;
/* 0xFC */ uint32_t clipTextureUnk;
} EffSubWork;
SIZE_ASSERT(EffSubWork, 0x100)

DECOMP_STATIC(EffSubWork * effsub_wp)

/*
    effdata.dat file header
*/
typedef struct
{
/* 0x00 */ void * offsets[16];
} EffDataHeader;
SIZE_ASSERT(EffDataHeader, 0x40)

// func start

void func_8005b534(wii::mtx::Mtx34 *mtx, wii::mtx::Vec3 *param_2);

void func_8005b60c(Unk32 *param_1, int param_2, Unk32 param_3, Unk32 param_4, Unk32 param_5);

void effSubInit(EffSubWork *wp);

void effSubDelete();

// per-frame
void effSubMain();

bool effSubEffdataLoaded();

void effSubLoad(int fileId);

// a lot
void effSubDispGX(double time, EffDataHeader *data, int param_3, wii::mtx::Mtx34 *param_4, u8 param_5, int param_6);

// unk
void effSubDispSub(EffDataHeader * data, int unk28, int id, wii::mtx::Mtx34 *mtx, double time, int param_6, u32 param_7);

// render helper, called with appropriate handle
void effSubDisp(u32 handle, wii::mtx::Mtx34 *mtx, f32 time);

void func_8005f9dc(Unk32 param_1);

void func_8005f9e8(double param_1, Unk32 param_2, GXColor *param_3, GXColor *param_4);

void effSubReplaceUnk1(double param_1, double param_2, double param_3, int param_4);

// likely just a regular set disp boundaries, but only called by effSub
void effSubMapWaterSetDispBoundaries(double dispBoundaryOriginX, double dispBoundaryOriginZ, double dispBoundaryWidthX, double dispBoundaryWidthZ, int param_5);

void func_8005fa9c(void *param_1, Unk32 param_2);

    // helpers

void effSubReplaceRGBA1(GXColor *param_1);

void effSubReplaceRGBA2(GXColor *param_1);

void effSubSetColorOverride(bool enable, GXColor *param_2, GXColor *param_3);

void effSubSetCullMode(int param_1);

void func_8005fb68(u32 p1);

void func_8005fb74(Unk32 param_1);

void func_8005fb80(u32 param_1, Unk32 param_2);

void func_8005fbe4(int param_1);

void func_8005fc3c(u32 param_1);

/*
e.g.                [ TODO: verify ]
    (0.0, 0.0, false)           - centers UV, no offset
    (0.0, 1.0, true)            - offsets UV, static
    (0.0, [time] * 0.02, true)  - offsets UV, driven by frameCount
*/
void effSubSetUVOffset(f32 u, f32 v, bool p3);

void func_8005fc48(double param_1, double param_2, unk8 param_3);

// Returns handle -- Used to generate a handle for a section:entry pair
u32 effSubDatSearch(char* sectionName, char* entryName);

// Used to get total frame count for a specific animation
u32 effSubDatGetNumFrames(u32 handle);

u32 func_8005ff78(int param_1, int param_2, int param_3);

int func_8006002c(int param_1, int param_2, int param_3, Unk32 param_4);

/*
used to automatically create handles for certain, usually global(?) funcs, or possible tex-specific

called 5 times initially to bind 
[
[system] EnvSpeculer0
[system] IndTexture0
[system] IndTexture1
[system] IndTexture2
[system] ClipTexture0
]
*/
u32 effSubResolveDatHandle(u32 handle, u32 p1);

Unk32 func_80060bc8();

Unk32 effSubEntry(char* name);

void effSubSetWaterEffColors(double y, GXColor *col1, GXColor *col2);

//return effSubWp->field134_0xe9;
u8 func_800611cc();

//       effSubWp->field134_0xe9 = param_1;
void func_800611d8(u8 param_1);

Unk32 func_800611e4(int param_1);

Unk32 effSubMapWaterCreateDispBoundaries(double posX, float *limitXOrigin, float *limitZOrigin, float *limitXWidth, float *limitZWidth);

CPP_WRAPPER_END()
