// Functions of lib/BSResource/BSResourcePCH in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <windows.h>
#include <new>
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <intrin.h>
#include <stdint.h>

// @f4 0x142aee6b0  bscore/bscoremath.h:46
extern float DEG_1_BSResourcePCH;
extern float DEG_10_BSResourcePCH;

// Derives one global setting from another at startup.
void init_DEG_10_BSResourcePCH()
{
    DEG_10_BSResourcePCH = DEG_1_BSResourcePCH * 10.0f;
}

// @f4 0x142aee6d0  bscore/bscoremath.h:53
extern float DEG_1_BSResourcePCH;
extern float DEG_120_BSResourcePCH;

// Derives one global setting from another at startup.
void init_DEG_120_BSResourcePCH()
{
    DEG_120_BSResourcePCH = DEG_1_BSResourcePCH * 120.0f;
}

// @f4 0x142aee6f0  bscore/bscoremath.h:54
extern float DEG_1_BSResourcePCH;
extern float DEG_135_BSResourcePCH;

// Derives one global setting from another at startup.
void init_DEG_135_BSResourcePCH()
{
    DEG_135_BSResourcePCH = DEG_1_BSResourcePCH * 135.0f;
}

// @f4 0x142aee710  bscore/bscoremath.h:55
extern float DEG_1_BSResourcePCH;
extern float DEG_150_BSResourcePCH;

// Derives one global setting from another at startup.
void init_DEG_150_BSResourcePCH()
{
    DEG_150_BSResourcePCH = DEG_1_BSResourcePCH * 150.0f;
}

// @f4 0x142aee730  bscore/bscoremath.h:47
extern float DEG_1_BSResourcePCH;
extern float DEG_15_BSResourcePCH;

// Derives one global setting from another at startup.
void init_DEG_15_BSResourcePCH()
{
    DEG_15_BSResourcePCH = DEG_1_BSResourcePCH * 15.0f;
}

// @f4 0x142aee750  bscore/bscoremath.h:56
extern float DEG_1_BSResourcePCH;
extern float DEG_180_BSResourcePCH;

// Derives one global setting from another at startup.
void init_DEG_180_BSResourcePCH()
{
    DEG_180_BSResourcePCH = DEG_1_BSResourcePCH * 180.0f;
}

// @f4 0x142aee770  bscore/bscoremath.h:44
extern float DEG_TO_RAD_BSResourcePCH;
extern float DEG_1_BSResourcePCH;

void init_DEG_1_BSResourcePCH()
{
    DEG_1_BSResourcePCH = DEG_TO_RAD_BSResourcePCH;
}

// @f4 0x142aee790  bscore/bscoremath.h:57
extern float DEG_1_BSResourcePCH;
extern float DEG_270_BSResourcePCH;

// Derives one global setting from another at startup.
void init_DEG_270_BSResourcePCH()
{
    DEG_270_BSResourcePCH = DEG_1_BSResourcePCH * 270.0f;
}

// @f4 0x142aee7b0  bscore/bscoremath.h:48
extern float DEG_1_BSResourcePCH;
extern float DEG_30_BSResourcePCH;

// Derives one global setting from another at startup.
void init_DEG_30_BSResourcePCH()
{
    DEG_30_BSResourcePCH = DEG_1_BSResourcePCH * 30.0f;
}

// @f4 0x142aee7d0  bscore/bscoremath.h:58
extern float DEG_1_BSResourcePCH;
extern float DEG_360_BSResourcePCH;

// Derives one global setting from another at startup.
void init_DEG_360_BSResourcePCH()
{
    DEG_360_BSResourcePCH = DEG_1_BSResourcePCH * 360.0f;
}

// @f4 0x142aee7f0  bscore/bscoremath.h:49
extern float DEG_1_BSResourcePCH;
extern float DEG_45_BSResourcePCH;

// Derives one global setting from another at startup.
void init_DEG_45_BSResourcePCH()
{
    DEG_45_BSResourcePCH = DEG_1_BSResourcePCH * 45.0f;
}

// @f4 0x142aee810  bscore/bscoremath.h:45
extern float DEG_1_BSResourcePCH;
extern float DEG_5_BSResourcePCH;

// Derives one global setting from another at startup.
void init_DEG_5_BSResourcePCH()
{
    DEG_5_BSResourcePCH = DEG_1_BSResourcePCH * 5.0f;
}

// @f4 0x142aee830  bscore/bscoremath.h:50
extern float DEG_1_BSResourcePCH;
extern float DEG_60_BSResourcePCH;

// Derives one global setting from another at startup.
void init_DEG_60_BSResourcePCH()
{
    DEG_60_BSResourcePCH = DEG_1_BSResourcePCH * 60.0f;
}

// @f4 0x142aee850  bscore/bscoremath.h:51
extern float DEG_1_BSResourcePCH;
extern float DEG_75_BSResourcePCH;

// Derives one global setting from another at startup.
void init_DEG_75_BSResourcePCH()
{
    DEG_75_BSResourcePCH = DEG_1_BSResourcePCH * 75.0f;
}

// @f4 0x142aee870  bscore/bscoremath.h:52
extern float DEG_1_BSResourcePCH;
extern float DEG_90_BSResourcePCH;

// Derives one global setting from another at startup.
void init_DEG_90_BSResourcePCH()
{
    DEG_90_BSResourcePCH = DEG_1_BSResourcePCH * 90.0f;
}
