/*
    effdrv handles effect animations
*/

#pragma once

#include <common.h>
#include <spm/filemgr.h>
#include <spm/camdrv.h>
#include <spm/npcdrv.h>
#include <wii/gx.h>
#include <wii/mtx.h>
#include <spm/eff_sub.h>

CPP_WRAPPER(spm::effdrv)

USING(spm::filemgr::FileEntry)
USING(spm::npcdrv::NPCEntry)
USING(wii::gx::GXTexObj)
USING(wii::mtx::Mtx34)
USING(wii::mtx::Vec3)
USING(spm::camdrv::CameraId)

struct _EffEntry;
typedef void (EffFunc)(struct _EffEntry * entry);

#define EFF_FLAG_SOFT_DELETED 4
#define EFF_FLAG_IN_USE 1

typedef struct _EffEntry
{
/* 0x00 */ u16 flags; // EFF_FLAG defines
/* 0x02 */ u16 type; // 0 or 1, groups entries for limits
/* 0x04 */ s32 releaseType; // 0 or 1, groups entries for freeing
                            // (1 means 'in battle', unused TTYD leftover)
/* 0x08 */ s32 count;
/* 0x0C */ void * userWork;
/* 0x10 */ EffFunc * mainFunc;
/* 0x14 */ const char * effName;
/* 0x18 */ char instanceName[16];
/* 0x28 */ u8 unknown_0x28[0x2c - 0x28];
} EffEntry;
SIZE_ASSERT(EffEntry, 0x2c)

typedef struct _EffSet
{
/* 0x00 */ short id;
/* 0x02 */ u8 unknown_0x2[0x4 - 0x2];
/* 0x04 */ u8 unknown_0x4[0x8 - 0x4];
/* 0x08 */ char name[16];
} EffSet;

typedef struct
{
/* 0x0 */ s32 curCount; // current number of active entries of this type
/* 0x4 */ s32 maxCount; // maximum number of active entries of this type allowed
} EffTypeStats;
SIZE_ASSERT(EffTypeStats, 0x8)

typedef struct
{
/* 0x000 */ s32 entryCount;
/* 0x004 */ EffEntry * entries; // array of entryCount length
/* 0x008 */ FileEntry * effectTpl;
/* 0x00C */ FileEntry * effectN64Tpl;
/* 0x010 */ spm::eff_sub::EffSubWork subWork;
/* 0x110 */ u8 unknown_0x10[0x11c - 0x110];
/* 0x11C */ EffTypeStats typeStats[2];
/* 0x12C */ u8 unknown_0x12c[0x134 - 0x12c];
} EffWork;
SIZE_ASSERT(EffWork, 0x134)

enum EffTargetType {
    TARGET_NULL,
    TARGET_MARIO,
    TARGET_NPC,
    TARGET_COORD,
    TARGET_FAIRY,
    TARGET_GUIDE
};

typedef struct
{
/* 0x00 */ s32 type; // EffTargetType
/* 0x04 */ u8 unknown_0x04[0x1c - 0x04];
} EffTarget_Mario;
SIZE_ASSERT(EffTarget_Mario, 0x1c)

typedef struct
{
/* 0x00 */ s32 type; // EffTargetType
/* 0x04 */ s32 npcId;
/* 0x08 */ NPCEntry * npcEntry;
/* 0x0C */ u8 unknown_0x08[0x1c - 0x0c];
} EffTarget_NPC;
SIZE_ASSERT(EffTarget_NPC, 0x1c)

typedef struct
{
/* 0x00 */ s32 type; // EffTargetType
/* 0x04 */ Vec3 pos;
/* 0x10 */ Vec3 offset; // conjectural, untested
} EffTarget_Coord;
SIZE_ASSERT(EffTarget_Coord, 0x1c)

typedef struct
{
/* 0x00 */ s32 type; // EffTargetType
/* 0x04 */ s32 fairyId;
/* 0x08 */ u8 unknown_0x08[0x1c - 0x08];
} EffTarget_Fairy;
SIZE_ASSERT(EffTarget_Fairy, 0x1c)

typedef struct
{
/* 0x00 */ s32 type; // EffTargetType
/* 0x04 */ u8 unknown_0x04[0x1c - 0x04];
} EffTarget_Guide;
SIZE_ASSERT(EffTarget_Guide, 0x1c)

typedef union
{
    EffTarget_Mario mario;
    EffTarget_NPC npc;
    EffTarget_Coord coord;
    EffTarget_Fairy fairy;
    EffTarget_Guide guide;
} EffTargetUnion;

enum GravityType {
    GRAV_DOWN,
    GRAV_UP,
    GRAV_LEFT,
    GRAV_RIGHT
};

DECOMP_STATIC(EffWork effdrv_work)
DECOMP_STATIC(EffWork * effdrv_wp)

/*
    Allocates entries
*/
void effInit();

/*
    Gets a tex obj for a texture in the effect TPL
*/
void effGetTexObj(s32 id, GXTexObj * out);

UNKNOWN_FUNCTION(func_800615cc)

/*
    Gets a tex obj for a texture in the effect N64 TPL
*/
void effGetTexObjN64(s32 id, GXTexObj * out);

/*
    Frees all entries of the specified release type
*/
void effAutoRelease(s32 releaseType);

/*
    Creates an entry of type 0
*/
EffEntry * effEntry();

/*
    Creates an entry of the specified type
*/
EffEntry * effEntryType(s32 type);

/*
    Sets the name of an entry
*/
void effSetName(EffEntry * entry, const char * name);

/*
    Loads TPLs if not loaded, calls effSubMain and calls the mainFunc of each entry
*/
void effMain();

UNKNOWN_FUNCTION(func_80061a34)

bool effSystemFilesLoaded();

/*
    Delete an entry
*/
void effDelete(EffEntry * entry);
void effSoftDelete(EffEntry * entry);

/*
    Gets an entry by name
*/
EffEntry * effNameToPtr(const char * name);

EffSet * effGetSet(const char * effectName);

int effFireCountEntries(f32 distanceLimit, Vec3 *pos);

s32 effKamereFlashCheckOpaque();

UNKNOWN_FUNCTION(func_80061e18)

bool effGetTargetParams(EffTargetUnion *target, GravityType gravType, f32 offsetX, f32 offsetY, f32 *outX, f32 *outY, f32 *outZ, Vec3 *outOffset, f32 *outScaleX, f32 *outScaleY, f32 *outScaleZ, f32 *outAngleY, f32 *outAngleZ);
bool effGetTargetParamsMtx(EffTargetUnion *target, BOOL billboardX, f32 offsetX, f32 offsetY, f32 offsetZ, f32 scaleX, f32 scaleY, f32 scaleZ, Mtx34 outMtx, Vec3 *outRightVec, Vec3 *outUpVec);

UNKNOWN_FUNCTION(func_80062d04)
UNKNOWN_FUNCTION(func_80062f9c)
UNKNOWN_FUNCTION(func_800630b8)
UNKNOWN_FUNCTION(func_80063130)


void effSetTargetNull(EffTargetUnion *target);
EffTargetType effGetTargetType(EffTarget_NPC *target);
void effSetTargetMario(EffTargetUnion *target);
void effSetTargetNPC(EffTargetUnion *target, int evtId, char *npcName);
void effSetTargetCoord(EffTargetUnion *target, f32 x, f32 y, f32 z, f32 offsetX, f32 offsetY, f32 offsetZ);
void effSetTargetFairy(EffTargetUnion *target, int fairyId); //unsure on ID
void effSetTargetGuide(EffTargetUnion *target);
int effGetTargetCamId(EffTargetUnion *target);


void effSetOffscreen(char *name);
void effDeleteOffscreen(char *name);
int effGetOffscreenId();
EffEntry *effEventCharmEntry(f32 p1, f32 p2, f32 p3, f32 p4);

// gradiant (top-bottom) text colors
enum effColorType {
        redToPink,
        greenToYellow,
        orangeToYellow,
        white,
        goldToCream
    };

CPP_WRAPPER_END()

/* Umbrella header for all effEntry commands to be consolidated*/
#include <spm/eff/eff_spm_recovery.h>
#include <spm/eff/eff_zunbaba.h> //80093408
#include <spm/eff/eff_fukidashi.h> //800c3c30
#include <spm/eff/eff_fuki_statui.h>
#include <spm/eff/eff_gonbaba_breath.h>
#include <spm/eff/eff_kemuri_test.h>
#include <spm/eff/eff_mario_balloon.h>
#include <spm/eff/eff_miss_star.h>
#include <spm/eff/eff_mizutama.h>
#include <spm/eff/eff_mobj_broken.h>
#include <spm/eff/eff_nice.h>
#include <spm/eff/eff_sheep.h>
#include <spm/eff/eff_updown.h>
#include <spm/eff/eff_ultra_mario.h>
#include <spm/eff/eff_audience.h>
#include <spm/eff/eff_counter.h>
#include <spm/eff/eff_tamara.h>
#include <spm/eff/eff_event_fire.h>
#include <spm/eff/eff_score.h>



#include <spm/eff/eff_ddtas_block.h>
#include <spm/eff/eff_fire.h>
#include <spm/eff/eff_happy_flower.h>
#include <spm/eff/eff_map_block_del.h>
#include <spm/eff/eff_nice.h>
#include <spm/eff/eff_small_star_n64.h>
#include <spm/eff/eff_spm_confetti.h>
#include <spm/eff/eff_spm_hit.h>
#include <spm/eff/eff_spm_spindash.h>
#include <spm/eff/eff_stage_start.h>

CPP_WRAPPER(spm::effdrv)

// ===== effEntries =====

// [eff_spm_recovery.h]
    /* effSpmRecoveryEntry
    EffEntry * effSpmRecoveryEntry(f32 x, f32 y, f32 z, int hp);

    XYZ - spawn position of the effect
    hp - amount of HP the effect heals, shown as a number in the effect's animation.

    */
    USING(spm::eff_spm_recovery::effSpmRecoveryEntry)

    /* effSpmRecoverySetTargetMario
    void effSpmRecoverySetTargetMario(EffEntry *eff);
    */
    USING(spm::eff_spm_recovery::effSpmRecoverySetTargetMario)

    /* effSpmRecoverySetTargetNPC
    void effSpmRecoverySetTargetNPC(EffEntry *eff);
    */
    USING(spm::eff_spm_recovery::effSpmRecoverySetTargetNPC)

    /* effSpmRecoverySubAEntry
    EffEntry *effSpmRecoverySubAEntry(EffTarget_Mario *p1, u32 p2);
    */
    USING(spm::eff_spm_recovery::effSpmRecoverySubAEntry)

    /* effSpmRecoverySubBEntry
    EffEntry *effSpmRecoverySubBEntry(f32 *p1, u32 p2);
    */
    USING(spm::eff_spm_recovery::effSpmRecoverySubBEntry)

    /* effSpmRecoverySubDEEntry
    EffEntry *effSpmRecoverySubDEEntry(f32 p1, u32 *p2);
    */
    USING(spm::eff_spm_recovery::effSpmRecoverySubDEEntry)

    /* effSpmRecoveryMain
    void effSpmRecoveryMain();
    */
    USING(spm::eff_spm_recovery::effSpmRecoveryMain)

    /* effSpmRecoverySubAMain
    void effSpmRecoverySubAMain(EffEntry *p1);
    */
    USING(spm::eff_spm_recovery::effSpmRecoverySubAMain)

    /* effSpmRecoverySubCMain
    void effSpmRecoverySubCMain(EffEntry *p1);
    */
    USING(spm::eff_spm_recovery::effSpmRecoverySubCMain)

    /* effSpmRecoverySubBMain
    void effSpmRecoverySubBMain(EffEntry *p1);
    */
    USING(spm::eff_spm_recovery::effSpmRecoverySubBMain)

    /* effSpmRecoverySubDEMain
    void effSpmRecoverySubDEMain(EffEntry *p1);
    */
    USING(spm::eff_spm_recovery::effSpmRecoverySubDEMain)

    /* func_800928f8
    UNKNOWN_FUNCTION(func_800928f8)
    */
    USING(spm::eff_spm_recovery::func_800928f8)

    /* effSpmRecoverySubADisp
    void effSpmRecoverySubADisp(CameraId p1, u32 p2);
    */
    USING(spm::eff_spm_recovery::effSpmRecoverySubADisp)

    /* effSpmRecoverySubCDisp
    void effSpmRecoverySubCDisp(CameraId p1, u32 p2);
    */
    USING(spm::eff_spm_recovery::effSpmRecoverySubCDisp)

    /* effSpmRecoverySubBDisp
    void effSpmRecoverySubBDisp(CameraId p1, u32 p2);
    */
    USING(spm::eff_spm_recovery::effSpmRecoverySubBDisp)

    /* effSpmRecoverySubDEDisp
    void effSpmRecoverySubDEDisp(CameraId p1, u32 p2);
    */
    USING(spm::eff_spm_recovery::effSpmRecoverySubDEDisp)


// [eff_zunbaba.h]

        /* effZunbabaEntry
    EffEntry *effZunbabaEntry(f32 x, f32 y, f32 z, f32 scale, u32 variant);
    */
    USING(spm::eff_zunbaba::effZunbabaEntry)

    /* effZunbabaMain
    void effZunbabaMain(EffEntry *eff);
    */
    USING(spm::eff_zunbaba::effZunbabaMain)

    /* effZunbabaDisp
    void effZunbabaDisp(CameraId p1, u32 p2);
    */
    USING(spm::eff_zunbaba::effZunbabaDisp)

    /* func_800c1838
    UNKNOWN_FUNCTION(func_800c1838)
    */
    USING(spm::eff_zunbaba::func_800c1838)

    /* func_800c1938
    UNKNOWN_FUNCTION(func_800c1938)
    */
    USING(spm::eff_zunbaba::func_800c1938)

    /* func_800c1944
    UNKNOWN_FUNCTION(func_800c1944)
    */
    USING(spm::eff_zunbaba::func_800c1944)

    /* func_800c1a48
    UNKNOWN_FUNCTION(func_800c1a48)
    */
    USING(spm::eff_zunbaba::func_800c1a48)

// [misc]
    /*
    eff_n64
        Not on own script bc only 1 func in namespace
    */
    void effSetVtxDescN64(u32 p1);

    /*
// [eff_small_star_n64.h]
    /* effSmallStarEntry
    EffEntry *effSmallStarEntry(f32 x, f32 y, f32 z, f32 dirX, f32 dirY, f32 dirZ, s32 variant, s32 count);
    */
    USING(spm::eff_small_star_n64::effSmallStarEntry)

    /* effSmallStarMain
    void effSmallStarMain(EffEntry *eff);
    */
    USING(spm::eff_small_star_n64::effSmallStarMain)

    /* effSmallStarDisp
    void effSmallStarDisp(CameraId p1, EffEntry *eff);
    */
    USING(spm::eff_small_star_n64::effSmallStarDisp)


// [eff_fire.h]
    /* effFireEntry
    EffEntry * effFireEntry(f32 x, f32 y, f32 z, f32 scale, s32 type, s32 duration);
    */
    USING(spm::eff_fire::effFireEntry)

    /* effFireMain
    void effFireMain(EffEntry *eff);
    */
    USING(spm::eff_fire::effFireMain)

    /* effFireDisp
    void effFireDisp(CameraId p1, EffEntry *eff);
    */
    USING(spm::eff_fire::effFireDisp)

    /* effFireDisp_Offscreen
    void effFireDisp_Offscreen(u32 unk, EffEntry *eff);
    */
    USING(spm::eff_fire::effFireDisp_Offscreen)


// [eff_fukidashi.h]
    /* effFukidashiEntry
    EffEntry *effFukidashiEntry(f32 p1, f32 p2, f32 p3, f32 p4, f32 p5, u32 p6, f32 p7, f32 p8, char *p9);
    */
    USING(spm::eff_fukidashi::effFukidashiEntry)

    /* effFukidashiMain
    void effFukidashiMain(EffEntry *eff);
    */
    USING(spm::eff_fukidashi::effFukidashiMain)

    /* effFukidashiDisp
    void effFukidashiDisp(CameraId p1, u32 p2);
    */
    USING(spm::eff_fukidashi::effFukidashiDisp)


// [eff_fuki_statui.h]
    /* effFukiStatuiEntry
    EffEntry *effFukiStatuiEntry(f32 x, f32 y, f32 z, u32 curseType);
    */
    USING(spm::eff_fuki_statui::effFukiStatuiEntry)

    /* effFukiStatuiSetPos
    void effFukiStatuiSetPos(f32 x, f32 y, f32 z, EffEntry *eff);
    */
    USING(spm::eff_fuki_statui::effFukiStatuiSetPos)

    /* effFukiStatuiMain
    void effFukiStatuiMain(EffEntry *eff);
    */
    USING(spm::eff_fuki_statui::effFukiStatuiMain)

    /* effFukiStatuiDisp
    void effFukiStatuiDisp(CameraId p1, u32 p2);
    */
    USING(spm::eff_fuki_statui::effFukiStatuiDisp)

// [eff_gonbaba_breath.h]
    /* effGonbabaBreathSubInit
    void effGonbabaBreathSubInit(EffGonbabaBreath *effWork, u32 i, int variant);
    */
    USING(spm::eff_gonbaba_breath::effGonbabaBreathSubInit)

    /* effGonbabaBreathEntry
    EffEntry * effGonbabaBreathEntry(f32 x, f32 y, f32 z, f32 scale, s32 type, s32 duration);
    */
    USING(spm::eff_gonbaba_breath::effGonbabaBreathEntry)

    /* effGonbabaBreathMain
    void effGonbabaBreathMain(EffEntry* eff);
    */
    USING(spm::eff_gonbaba_breath::effGonbabaBreathMain)

    /* effGonbabaBreathDisp
    void effGonbabaBreathDisp(CameraId p1, EffEntry *eff);
    */
    USING(spm::eff_gonbaba_breath::effGonbabaBreathDisp)

    /* effGonbabaBreathSubDelete
    void effGonbabaBreathSubDelete(EffEntry *p1, int variant);
    */
    USING(spm::eff_gonbaba_breath::effGonbabaBreathSubDelete)

    /* effGonbabaBreathGetFront
    void effGonbabaBreathGetFront(EffEntry *eff, Vec3 *outVec3);
    */
    USING(spm::eff_gonbaba_breath::effGonbabaBreathGetFront)

    /* effGonbabaBreathGetMtx
    void effGonbabaBreathGetMtx(EffEntry *eff, Mtx34 *outMtx);
    */
    USING(spm::eff_gonbaba_breath::effGonbabaBreathGetMtx)

    /* effGonbabaBreathGetSubMtx
    f32 effGonbabaBreathGetSubMtx(EffEntry *eff, int index, Mtx34 *baseMtx, Mtx34 *outMtx);
    */
    USING(spm::eff_gonbaba_breath::effGonbabaBreathGetSubMtx)

// [eff_kemuri_test.h]
    /* effKemuriTestEntry
    char *effKemuriTestEntry(f32 x, f32 y, f32 z, f32 scale, u32 variant);
    */
    USING(spm::eff_kemuri_test::effKemuriTestEntry)

    /* effKemuriTestMain
    void effKemuriTestMain(EffEntry *eff);
    */
    USING(spm::eff_kemuri_test::effKemuriTestMain)

    /* effKemuriTestDisp
    void effKemuriTestDisp(CameraId p1, u32 p2);
    */
    USING(spm::eff_kemuri_test::effKemuriTestDisp)

    /* effKemuriTestSetCamId
    void effKemuriTestSetCamId(EffEntry *eff, CameraId id);
    */
    USING(spm::eff_kemuri_test::effKemuriTestSetCamId)

    /* func_800c9788
    void func_800c9788(EffEntry *eff);
    */
    USING(spm::eff_kemuri_test::func_800c9788)

    /* func_800c9798
    void func_800c9798(EffEntry *eff);
    */
    USING(spm::eff_kemuri_test::func_800c9798)

    /* func_800c9860
    void func_800c9860(EffEntry *eff, f32 p2, f32 p3, char p4);
    */
    USING(spm::eff_kemuri_test::func_800c9860)

// [eff_mario_balloon.h]
    /* effMarioBalloonEntry
    EffEntry *effMarioBalloonEntry(int variant, u32 p2);
    */
    USING(spm::eff_mario_balloon::effMarioBalloonEntry)

    /* effMarioBalloonMain
    void effMarioBalloonMain(EffEntry *eff);
    */
    USING(spm::eff_mario_balloon::effMarioBalloonMain)

    /* effMarioBalloonDisp
    void effMarioBalloonDisp(CameraId id, EffEntry *eff);
    */
    USING(spm::eff_mario_balloon::effMarioBalloonDisp)

// [eff_miss_star.h]
    /* effMissStarEntry
    EffEntry *effMissStarEntry(f32 x, f32 y, f32 z, int count, u32 p5, u32 p6);
    */
    USING(spm::eff_miss_star::effMissStarEntry)

    /* effMissStarMain
    void effMissStarMain(EffEntry *eff);
    */
    USING(spm::eff_miss_star::effMissStarMain)

    /* effMissStarDisp
    void effMissStarDisp(CameraId id, EffEntry *eff);
    */
    USING(spm::eff_miss_star::effMissStarDisp)


// [eff_mizutama.h]
    /* effMizutamaEntry
    EffEntry *effMizutamaEntry(f32 x, f32 y, f32 z, f32 p4, u32 p5);
    */
    USING(spm::eff_mizutama::effMizutamaEntry)

    /* effMizutamaMain
    void effMizutamaMain(EffEntry *eff);
    */
    USING(spm::eff_mizutama::effMizutamaMain)

    /* effMizutamaDisp
    void effMizutamaDisp(CameraId id, EffEntry *eff);
    */
    USING(spm::eff_mizutama::effMizutamaDisp)

// [eff_mobj_broken.h]
    /* effMobjBrokenEntry
    EffEntry *effMobjBrokenEntry(f32 x, f32 y, f32 z, int variant);
    */
    USING(spm::eff_mobj_broken::effMobjBrokenEntry)

    /* effMobjBrokenMain
    void effMobjBrokenMain(EffEntry *eff);
    */
    USING(spm::eff_mobj_broken::effMobjBrokenMain)

    /* effMobjBrokenDisp
    void effMobjBrokenDisp(CameraId id, EffEntry *eff);
    */
    USING(spm::eff_mobj_broken::effMobjBrokenDisp)

// [eff_nice.h]
    /* effNiceGXSub
    void effNiceGXSub(u32 p1);
    */
    USING(spm::eff_nice::effNiceGXSub)

    /* effNiceDispSub
    void effNiceDispSub(CameraId p1, EffEntry *eff);
    */
    USING(spm::eff_nice::effNiceDispSub)

    /* effNiceAsyncLoadText
    bool effNiceAsyncLoadText(u32 p1);
    */
    USING(spm::eff_nice::effNiceAsyncLoadText)

    /* effNiceGx
    void effNiceGx(u32 p1);
    */
    USING(spm::eff_nice::effNiceGx)

    /* effNiceEntry
    EffEntry *effNiceEntry(f32 x, f32 y, f32 z, f32 p4, u32 p5);
    */
    USING(spm::eff_nice::effNiceEntry)

    /* effNiceMain
    void effNiceMain(EffEntry *eff);
    */
    USING(spm::eff_nice::effNiceMain)

    /* effNiceDisp
    void effNiceDisp(CameraId id, EffEntry *eff);
    */
    USING(spm::eff_nice::effNiceDisp)


// [misc]
    void effDrawNumber(Mtx34 *mtx, effColorType col, s32 num, u8 alpha, u32 p5);

// [eff_sheep.h]
    /* effSheepEntry
    EffEntry *effSheepEntry(f32 x, f32 y, f32 z, u32 p4);
    */
    USING(spm::eff_sheep::effSheepEntry)

    /* effSheepMain
    void effSheepMain(EffEntry *eff);
    */
    USING(spm::eff_sheep::effSheepMain)

    /* effSheepDisp
    void effSheepDisp(CameraId id, EffEntry *eff);
    */
    USING(spm::eff_sheep::effSheepDisp)

// [eff_updown.h]
    /* effUpdownEntry
    EffEntry *effUpdownEntry(f32 x, f32 y, f32 z, int type, f32 num, u32 p6);
    */
    USING(spm::eff_updown::effUpdownEntry)

    /* effUpdownMain
    void effUpdownMain(EffEntry *eff);
    */
    USING(spm::eff_updown::effUpdownMain)

    /* effUpdownDrawQuad
    void effUpdownDrawQuad(f32 x, f32 y, f32 width, f32 height, f32 uMax, f32 vMax, effColorType col, u8 alpha);
    */
    USING(spm::eff_updown::effUpdownDrawQuad)

    /* effUpdownDisp
    void effUpdownDisp(CameraId id, EffEntry *eff);
    */
    USING(spm::eff_updown::effUpdownDisp)

// [eff_ultra_mario.h]
    /* effUltraMarioEntry
    EffEntry *effUltraMarioEntry(f32 x, f32 y, f32 z, int variant);
    */
    USING(spm::eff_ultra_mario::effUltraMarioEntry)

    /* effUltraMarioMain
    void effUltraMarioMain(EffEntry *eff);
    */
    USING(spm::eff_ultra_mario::effUltraMarioMain)

    /* effUltraMarioDisp
    void effUltraMarioDisp(CameraId id, EffEntry *eff);
    */
    USING(spm::eff_ultra_mario::effUltraMarioDisp)

    /* effUltraMarioIsDone
    bool effUltraMarioIsDone(EffEntry *eff);
    */
    USING(spm::eff_ultra_mario::effUltraMarioIsDone)

    /* effUltraMario2Entry
    EffEntry *effUltraMario2Entry(f32 x, f32 y, f32 z, u32 p4);
    */
    USING(spm::eff_ultra_mario::effUltraMario2Entry)

    /* effUltraMario2Main
    void effUltraMario2Main(EffEntry *eff);
    */
    USING(spm::eff_ultra_mario::effUltraMario2Main)

    /* effUltraMario2Disp
    void effUltraMario2Disp(CameraId id, EffEntry *eff);
    */
    USING(spm::eff_ultra_mario::effUltraMario2Disp)

// [eff_audience.h]
    /* effAudienceEntry
    EffEntry *effAudienceEntry(f32 x, f32 y, f32 z, u32 p4, u32 p5);
    */
    USING(spm::eff_audience::effAudienceEntry)

    /* effAudienceMain
    void effAudienceMain(EffEntry *eff);
    */
    USING(spm::eff_audience::effAudienceMain)

    /* effAudienceDisp
    void effAudienceDisp(CameraId id, EffEntry *eff);
    */
    USING(spm::eff_audience::effAudienceDisp)

    /* effAudienceNextStage
    void effAudienceNextStage(EffEntry *eff, int stage);
    */
    USING(spm::eff_audience::effAudienceNextStage)

// [eff_counter.h]
    /* effCounter
    EffEntry *effCounter(f32 x, f32 y, f32 z, f32 p4);
    */
    USING(spm::eff_counter::effCounter)

    /* effCounterMain
    void effCounterMain(EffEntry *eff);
    */
    USING(spm::eff_counter::effCounterMain)

    /* effCounterDisp
    void effCounterDisp(CameraId id, EffEntry *eff);
    */
    USING(spm::eff_counter::effCounterDisp)

// [eff_tamara.h]
    /* effTamaraEntry
    EffEntry *effTamaraEntry(f32 x, f32 y, f32 z, f32 p4, u32 p5);
    */
    USING(spm::eff_tamara::effTamaraEntry)

    /* effTamaraMain
    void effTamaraMain(EffEntry *eff);
    */
    USING(spm::eff_tamara::effTamaraMain)

    /* effTamaraDisp
    void effTamaraDisp(CameraId id, EffEntry *eff);
    */
    USING(spm::eff_tamara::effTamaraDisp)

// [eff_event_fire.h]
    /* effEventFire2Entry
    EffEntry *effEventFire2Entry(f32 x, f32 y, f32 z, f32 p4, u32 p5);
    */
    USING(spm::eff_event_fire::effEventFire2Entry)

    /* effEventFire2SetPos
    void effEventFire2SetPos(f32 x, f32 y, f32 z, EffEntry *eff);
    */
    USING(spm::eff_event_fire::effEventFire2SetPos)

    /* effEventFire2GetPos
    void effEventFire2GetPos(EffEntry *eff, f32 x, f32 y, f32 z);
    */
    USING(spm::eff_event_fire::effEventFire2GetPos)

    /* effEventFire2SetScale
    void effEventFire2SetScale(f32 scale, EffEntry *eff);
    */
    USING(spm::eff_event_fire::effEventFire2SetScale)

    /* effEventFire2Main
    void effEventFire2Main(EffEntry *eff);
    */
    USING(spm::eff_event_fire::effEventFire2Main)

    /* effEventFire2Disp
    void effEventFire2Disp(CameraId id, EffEntry *eff);
    */
    USING(spm::eff_event_fire::effEventFire2Disp)

// [eff_score.h]
    /* effScoreEntry
    EffEntry *effScoreEntry(f32 x, f32 y, f32 z, u32 p4, int xp, int multiplier);
    */
    USING(spm::eff_score::effScoreEntry)

    /* effScoreMain
    void effScoreMain(EffEntry *eff);
    */
    USING(spm::eff_score::effScoreMain)

    /* effScoreDisp
    void effScoreDisp(CameraId id, EffEntry *eff);
    */
    USING(spm::eff_score::effScoreDisp)


void effStageStartMain(EffEntry * effEntry);

void FUN_80091788(EffEntry * entry);
void FUN_80091794(EffEntry * entry);
EffEntry * effStageStartEntry(u32 Chapter, u32 Level);
int effStageStartAdvanceIfReady(EffEntry * entry);

EffEntry * FUN_80254ea4(double p1, double p2, double p3, double p4, u32 p5);
EffEntry * FUN_8024f9f8(int p1);



void effSubLoad(int);










/* effSpmVoltEntry
XY - spawn position of the effect
param_3 - pointer to an int, presumably mode-type?
param_4 - damage?
*/
EffEntry * effSpmVoltEntry(f32 x, f32 y, EffEntry *param_3, int param_4);


EffEntry * effGonbabaBreathEntry(f32 x, f32 y, f32 z, f32 p4, int p5, int p6);


/* effItemThunderEntry
XYZ - unsure; don't seem used directly, maybe passed as args in the process of a higher level func?
param_4 - type(?)
    0: flashes whole screen with white/inverted color then disappears
    1: spawns 'electricity star' effect on mario
param_5 - count(?)
    x: seems to dictate how many times the effect spawns, with a delay between each spawn. 
param_6 - time(?)
    x: seems to dictate how fast the effect spawns, with a delay between each spawn. Higher is slower.
param_7 - unk
param_8 - unk
*/
EffEntry * effItemThunderEntry(float x, float y, float z, s32 param_4, s32 param_5, s32 param_6, s32 param_7, s32 param_8);

/* effDamageStarEntry
userWork = size(0x24)
damageType (0 or 1) 
    0 = red bubble( Mario taking damage)
    1 = yellow bubble( enemy taking damage)
s32 displayed damage amount as an int
*/ 
EffEntry * effDamageStarEntry(float x, float y, float z,int damageType, s32 damage);







EffEntry* unk_800a845c(s32 type);
void unk_80061a18(EffEntry* entry, int blob, char name);

CPP_WRAPPER_END()