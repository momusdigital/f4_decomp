// Functions of lib/BSAnimation/BSAnimationPCH in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stdint.h>
#include <xmmintrin.h>
#include <emmintrin.h>
#include <intrin.h>

// @f4 0x142ae1540  bscore/bscoremath.h:46
extern float DEG_1_BSAnimationPCH;
extern float DEG_10_BSAnimationPCH;

// Derives one global setting from another at startup.
void init_DEG_10_BSAnimationPCH()
{
    DEG_10_BSAnimationPCH = DEG_1_BSAnimationPCH * 10.0f;
}

// @f4 0x142ae1560  bscore/bscoremath.h:53
extern float DEG_1_BSAnimationPCH;
extern float DEG_120_BSAnimationPCH;

// Derives one global setting from another at startup.
void init_DEG_120_BSAnimationPCH()
{
    DEG_120_BSAnimationPCH = DEG_1_BSAnimationPCH * 120.0f;
}

// @f4 0x142ae1580  bscore/bscoremath.h:54
extern float DEG_1_BSAnimationPCH;
extern float DEG_135_BSAnimationPCH;

// Derives one global setting from another at startup.
void init_DEG_135_BSAnimationPCH()
{
    DEG_135_BSAnimationPCH = DEG_1_BSAnimationPCH * 135.0f;
}

// @f4 0x142ae15a0  bscore/bscoremath.h:55
extern float DEG_1_BSAnimationPCH;
extern float DEG_150_BSAnimationPCH;

// Derives one global setting from another at startup.
void init_DEG_150_BSAnimationPCH()
{
    DEG_150_BSAnimationPCH = DEG_1_BSAnimationPCH * 150.0f;
}

// @f4 0x142ae15c0  bscore/bscoremath.h:47
extern float DEG_1_BSAnimationPCH;
extern float DEG_15_BSAnimationPCH;

// Derives one global setting from another at startup.
void init_DEG_15_BSAnimationPCH()
{
    DEG_15_BSAnimationPCH = DEG_1_BSAnimationPCH * 15.0f;
}

// @f4 0x142ae15e0  bscore/bscoremath.h:56
extern float DEG_1_BSAnimationPCH;
extern float DEG_180_BSAnimationPCH;

// Derives one global setting from another at startup.
void init_DEG_180_BSAnimationPCH()
{
    DEG_180_BSAnimationPCH = DEG_1_BSAnimationPCH * 180.0f;
}

// @f4 0x142ae1600  bscore/bscoremath.h:44
extern float DEG_TO_RAD_BSAnimationPCH;
extern float DEG_1_BSAnimationPCH;

void init_DEG_1_BSAnimationPCH()
{
    DEG_1_BSAnimationPCH = DEG_TO_RAD_BSAnimationPCH;
}

// @f4 0x142ae1620  bscore/bscoremath.h:57
extern float DEG_1_BSAnimationPCH;
extern float DEG_270_BSAnimationPCH;

// Derives one global setting from another at startup.
void init_DEG_270_BSAnimationPCH()
{
    DEG_270_BSAnimationPCH = DEG_1_BSAnimationPCH * 270.0f;
}

// @f4 0x142ae1640  bscore/bscoremath.h:48
extern float DEG_1_BSAnimationPCH;
extern float DEG_30_BSAnimationPCH;

// Derives one global setting from another at startup.
void init_DEG_30_BSAnimationPCH()
{
    DEG_30_BSAnimationPCH = DEG_1_BSAnimationPCH * 30.0f;
}

// @f4 0x142ae1660  bscore/bscoremath.h:58
extern float DEG_1_BSAnimationPCH;
extern float DEG_360_BSAnimationPCH;

// Derives one global setting from another at startup.
void init_DEG_360_BSAnimationPCH()
{
    DEG_360_BSAnimationPCH = DEG_1_BSAnimationPCH * 360.0f;
}

// @f4 0x142ae1680  bscore/bscoremath.h:49
extern float DEG_1_BSAnimationPCH;
extern float DEG_45_BSAnimationPCH;

// Derives one global setting from another at startup.
void init_DEG_45_BSAnimationPCH()
{
    DEG_45_BSAnimationPCH = DEG_1_BSAnimationPCH * 45.0f;
}

// @f4 0x142ae16a0  bscore/bscoremath.h:45
extern float DEG_1_BSAnimationPCH;
extern float DEG_5_BSAnimationPCH;

// Derives one global setting from another at startup.
void init_DEG_5_BSAnimationPCH()
{
    DEG_5_BSAnimationPCH = DEG_1_BSAnimationPCH * 5.0f;
}

// @f4 0x142ae16c0  bscore/bscoremath.h:50
extern float DEG_1_BSAnimationPCH;
extern float DEG_60_BSAnimationPCH;

// Derives one global setting from another at startup.
void init_DEG_60_BSAnimationPCH()
{
    DEG_60_BSAnimationPCH = DEG_1_BSAnimationPCH * 60.0f;
}

// @f4 0x142ae16e0  bscore/bscoremath.h:51
extern float DEG_1_BSAnimationPCH;
extern float DEG_75_BSAnimationPCH;

// Derives one global setting from another at startup.
void init_DEG_75_BSAnimationPCH()
{
    DEG_75_BSAnimationPCH = DEG_1_BSAnimationPCH * 75.0f;
}

// @f4 0x142ae1700  bscore/bscoremath.h:52
extern float DEG_1_BSAnimationPCH;
extern float DEG_90_BSAnimationPCH;

// Derives one global setting from another at startup.
void init_DEG_90_BSAnimationPCH()
{
    DEG_90_BSAnimationPCH = DEG_1_BSAnimationPCH * 90.0f;
}

// @f4 0x142ae1770  bshavok/bhkconvert.h:58
extern float fHk2BSScaleSC_BSAnimationPCH;
extern float fBS2HkScaleSC_BSAnimationPCH;

// Derives one global setting from another at startup.
void init_bhkConvert_fBS2HkScaleSC_BSAnimationPCH()
{
    fBS2HkScaleSC_BSAnimationPCH = 1.0f / fHk2BSScaleSC_BSAnimationPCH;
}

// @f4 0x142ae1790  bshavok/bhkconvert.h:61
extern float fBS2HkScaleSC_BSAnimationPCH;
extern float vBS2HkScaleSC_BSAnimationPCH;
extern float vBS2HkScaleSC_m128_f32_1_BSAnimationPCH;
extern float vBS2HkScaleSC_m128_f32_2_BSAnimationPCH;

void init_bhkConvert_vBS2HkScaleSC_BSAnimationPCH()
{
	vBS2HkScaleSC_BSAnimationPCH = fBS2HkScaleSC_BSAnimationPCH;
	vBS2HkScaleSC_m128_f32_1_BSAnimationPCH = fBS2HkScaleSC_BSAnimationPCH;
	vBS2HkScaleSC_m128_f32_2_BSAnimationPCH = fBS2HkScaleSC_BSAnimationPCH;
}

// @f4 0x142ae17c0  bshavok/bhkconvert.h:55
extern float fHk2BSScaleSC_BSAnimationPCH;
extern float vHk2BSScaleSC_BSAnimationPCH;
extern float vHk2BSScaleSC_m128_f32_1_BSAnimationPCH;
extern float vHk2BSScaleSC_m128_f32_2_BSAnimationPCH;

void init_bhkConvert_vHk2BSScaleSC_BSAnimationPCH()
{
	vHk2BSScaleSC_BSAnimationPCH = fHk2BSScaleSC_BSAnimationPCH;
	vHk2BSScaleSC_m128_f32_1_BSAnimationPCH = fHk2BSScaleSC_BSAnimationPCH;
	vHk2BSScaleSC_m128_f32_2_BSAnimationPCH = fHk2BSScaleSC_BSAnimationPCH;
}
