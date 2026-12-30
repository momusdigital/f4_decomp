// Functions of lib/BSGraphics/BSGraphicsPCH in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "Setting.h"
#include <stdlib.h>
#include <windows.h>
#include "BSTArray.h"
#include <stdint.h>
#include <xmmintrin.h>

// @f4 0x142af7030  bscore/bscoremath.h:46
extern float DEG_10_BSGraphicsPCH;
extern float DEG_1_BSGraphicsPCH;

void init_DEG_10_BSGraphicsPCH()
{
    DEG_10_BSGraphicsPCH = DEG_1_BSGraphicsPCH * 1e+01f;
}

// @f4 0x142af7050  bscore/bscoremath.h:53
extern float DEG_120_BSGraphicsPCH;
extern float DEG_1_BSGraphicsPCH;

void init_DEG_120_BSGraphicsPCH()
{
    DEG_120_BSGraphicsPCH = DEG_1_BSGraphicsPCH * 1.2e+02f;
}

// @f4 0x142af7070  bscore/bscoremath.h:54
extern float DEG_135_BSGraphicsPCH;
extern float DEG_1_BSGraphicsPCH;

void init_DEG_135_BSGraphicsPCH()
{
    DEG_135_BSGraphicsPCH = DEG_1_BSGraphicsPCH * 135.0f;
}

// @f4 0x142af7090  bscore/bscoremath.h:55
extern float DEG_150_BSGraphicsPCH;
extern float DEG_1_BSGraphicsPCH;

void init_DEG_150_BSGraphicsPCH()
{
    DEG_150_BSGraphicsPCH = DEG_1_BSGraphicsPCH * 1.5e+02f;
}

// @f4 0x142af70b0  bscore/bscoremath.h:47
extern float DEG_15_BSGraphicsPCH;
extern float DEG_1_BSGraphicsPCH;

void init_DEG_15_BSGraphicsPCH()
{
    DEG_15_BSGraphicsPCH = DEG_1_BSGraphicsPCH * 15.0f;
}

// @f4 0x142af70d0  bscore/bscoremath.h:56
extern float DEG_1_BSGraphicsPCH;
extern float real_43340000;
extern float DEG_180_BSGraphicsPCH;

// Scales the stored value by the constant factor.
void init_DEG_180_BSGraphicsPCH()
{
    DEG_180_BSGraphicsPCH = real_43340000 * DEG_1_BSGraphicsPCH;
}

// @f4 0x142af70f0  bscore/bscoremath.h:44
extern float DEG_TO_RAD_BSGraphicsPCH;
extern float DEG_1_BSGraphicsPCH;

void init_DEG_1_BSGraphicsPCH()
{
    DEG_1_BSGraphicsPCH = DEG_TO_RAD_BSGraphicsPCH;
}

// @f4 0x142af7110  bscore/bscoremath.h:57
extern float DEG_270_BSGraphicsPCH;
extern float DEG_1_BSGraphicsPCH;

void init_DEG_270_BSGraphicsPCH()
{
    DEG_270_BSGraphicsPCH = DEG_1_BSGraphicsPCH * 2.7e+02f;
}

// @f4 0x142af7130  bscore/bscoremath.h:48
extern float DEG_30_BSGraphicsPCH;
extern float DEG_1_BSGraphicsPCH;

void init_DEG_30_BSGraphicsPCH()
{
    DEG_30_BSGraphicsPCH = DEG_1_BSGraphicsPCH * 3e+01f;
}

// @f4 0x142af7150  bscore/bscoremath.h:58
extern float DEG_360_BSGraphicsPCH;
extern float DEG_1_BSGraphicsPCH;

void init_DEG_360_BSGraphicsPCH()
{
    DEG_360_BSGraphicsPCH = DEG_1_BSGraphicsPCH * 3.6e+02f;
}

// @f4 0x142af7170  bscore/bscoremath.h:49
extern float DEG_45_BSGraphicsPCH;
extern float DEG_1_BSGraphicsPCH;

void init_DEG_45_BSGraphicsPCH()
{
    DEG_45_BSGraphicsPCH = DEG_1_BSGraphicsPCH * 45.0f;
}

// @f4 0x142af7190  bscore/bscoremath.h:45
extern float DEG_5_BSGraphicsPCH;
extern float DEG_1_BSGraphicsPCH;

void init_DEG_5_BSGraphicsPCH()
{
    DEG_5_BSGraphicsPCH = DEG_1_BSGraphicsPCH * 5.0f;
}

// @f4 0x142af71b0  bscore/bscoremath.h:50
extern float DEG_60_BSGraphicsPCH;
extern float DEG_1_BSGraphicsPCH;

void init_DEG_60_BSGraphicsPCH()
{
    DEG_60_BSGraphicsPCH = DEG_1_BSGraphicsPCH * 6e+01f;
}

// @f4 0x142af71d0  bscore/bscoremath.h:51
extern float DEG_75_BSGraphicsPCH;
extern float DEG_1_BSGraphicsPCH;

void init_DEG_75_BSGraphicsPCH()
{
    DEG_75_BSGraphicsPCH = DEG_1_BSGraphicsPCH * 75.0f;
}

// @f4 0x142af71f0  bscore/bscoremath.h:52
extern float DEG_90_BSGraphicsPCH;
extern float DEG_1_BSGraphicsPCH;

void init_DEG_90_BSGraphicsPCH()
{
    DEG_90_BSGraphicsPCH = DEG_1_BSGraphicsPCH * 9e+01f;
}
