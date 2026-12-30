// Functions of lib/BSHavok/BSHavokPCH in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include "hkPlanarPrelude.h"
#include <new>
#include <xmmintrin.h>
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <stdint.h>

// @f4 0x142af8f70  VC/xmemory0:627
void atexit_std_Error_objects_int_Generic_object_BSHavokPCH();
int atexit_atonexit(void (*fn)());

// src: RTTI (the destroyed object std_Error_objects_int_Generic_object is statically initialised with the std::_Generic_error_category vtable)
// Registers the exit-time destructor of that std::_Generic_error_category object (this unit's copy of the registration).
int RegisterExitDestructor_std_Generic_error_category()
{
    return atexit_atonexit(atexit_std_Error_objects_int_Generic_object_BSHavokPCH);
}

// @f4 0x142af8f80  VC/xmemory0:627
void atexit_std_Error_objects_int_Iostream_object_BSHavokPCH();
int atexit_atonexit(void (*fn)());

// src: RTTI (the destroyed object std_Error_objects_int_Iostream_object is statically initialised with the std::_Iostream_error_category vtable)
// Registers the exit-time destructor of that std::_Iostream_error_category object (this unit's copy of the registration).
int RegisterExitDestructor_std_Iostream_error_category()
{
    return atexit_atonexit(atexit_std_Error_objects_int_Iostream_object_BSHavokPCH);
}

// @f4 0x142af8f90  VC/xmemory0:627
void atexit_std_Error_objects_int_System_object_BSHavokPCH();
int atexit_atonexit(void (*fn)());

// src: RTTI (the destroyed object std_Error_objects_int_System_object is statically initialised with the std::_System_error_category vtable)
// Registers the exit-time destructor of that std::_System_error_category object (this unit's copy of the registration).
int RegisterExitDestructor_std_System_error_category()
{
    return atexit_atonexit(atexit_std_Error_objects_int_System_object_BSHavokPCH);
}

// @f4 0x142af8fc0  bscore/bscoremath.h:46
extern float DEG_1_BSHavokPCH;
extern float DEG_10_BSHavokPCH;

// Derives one global setting from another at startup.
void init_DEG_10_BSHavokPCH()
{
    DEG_10_BSHavokPCH = DEG_1_BSHavokPCH * 10.0f;
}

// @f4 0x142af8fe0  bscore/bscoremath.h:53
extern float DEG_1_BSHavokPCH;
extern float DEG_120_BSHavokPCH;

// Derives one global setting from another at startup.
void init_DEG_120_BSHavokPCH()
{
    DEG_120_BSHavokPCH = DEG_1_BSHavokPCH * 120.0f;
}

// @f4 0x142af9000  bscore/bscoremath.h:54
extern float DEG_1_BSHavokPCH;
extern float DEG_135_BSHavokPCH;

// Derives one global setting from another at startup.
void init_DEG_135_BSHavokPCH()
{
    DEG_135_BSHavokPCH = DEG_1_BSHavokPCH * 135.0f;
}

// @f4 0x142af9020  bscore/bscoremath.h:55
extern float DEG_1_BSHavokPCH;
extern float DEG_150_BSHavokPCH;

// Derives one global setting from another at startup.
void init_DEG_150_BSHavokPCH()
{
    DEG_150_BSHavokPCH = DEG_1_BSHavokPCH * 150.0f;
}

// @f4 0x142af9040  bscore/bscoremath.h:47
extern float DEG_1_BSHavokPCH;
extern float DEG_15_BSHavokPCH;

// Derives one global setting from another at startup.
void init_DEG_15_BSHavokPCH()
{
    DEG_15_BSHavokPCH = DEG_1_BSHavokPCH * 15.0f;
}

// @f4 0x142af9060  bscore/bscoremath.h:56
extern float DEG_1_BSHavokPCH;
extern float DEG_180_BSHavokPCH;

// Derives one global setting from another at startup.
void init_DEG_180_BSHavokPCH()
{
    DEG_180_BSHavokPCH = DEG_1_BSHavokPCH * 180.0f;
}

// @f4 0x142af9080  bscore/bscoremath.h:44
extern float DEG_TO_RAD_BSHavokPCH;
extern float DEG_1_BSHavokPCH;

void init_DEG_1_BSHavokPCH()
{
    DEG_1_BSHavokPCH = DEG_TO_RAD_BSHavokPCH;
}

// @f4 0x142af90a0  bscore/bscoremath.h:57
extern float DEG_1_BSHavokPCH;
extern float DEG_270_BSHavokPCH;

// Derives one global setting from another at startup.
void init_DEG_270_BSHavokPCH()
{
    DEG_270_BSHavokPCH = DEG_1_BSHavokPCH * 270.0f;
}

// @f4 0x142af90c0  bscore/bscoremath.h:48
extern float DEG_1_BSHavokPCH;
extern float DEG_30_BSHavokPCH;

// Derives one global setting from another at startup.
void init_DEG_30_BSHavokPCH()
{
    DEG_30_BSHavokPCH = DEG_1_BSHavokPCH * 30.0f;
}

// @f4 0x142af90e0  bscore/bscoremath.h:58
extern float DEG_1_BSHavokPCH;
extern float DEG_360_BSHavokPCH;

// Derives one global setting from another at startup.
void init_DEG_360_BSHavokPCH()
{
    DEG_360_BSHavokPCH = DEG_1_BSHavokPCH * 360.0f;
}

// @f4 0x142af9100  bscore/bscoremath.h:49
extern float DEG_1_BSHavokPCH;
extern float DEG_45_BSHavokPCH;

// Derives one global setting from another at startup.
void init_DEG_45_BSHavokPCH()
{
    DEG_45_BSHavokPCH = DEG_1_BSHavokPCH * 45.0f;
}

// @f4 0x142af9120  bscore/bscoremath.h:45
extern float DEG_1_BSHavokPCH;
extern float DEG_5_BSHavokPCH;

// Derives one global setting from another at startup.
void init_DEG_5_BSHavokPCH()
{
    DEG_5_BSHavokPCH = DEG_1_BSHavokPCH * 5.0f;
}

// @f4 0x142af9140  bscore/bscoremath.h:50
extern float DEG_1_BSHavokPCH;
extern float DEG_60_BSHavokPCH;

// Derives one global setting from another at startup.
void init_DEG_60_BSHavokPCH()
{
    DEG_60_BSHavokPCH = DEG_1_BSHavokPCH * 60.0f;
}

// @f4 0x142af9160  bscore/bscoremath.h:51
extern float DEG_1_BSHavokPCH;
extern float DEG_75_BSHavokPCH;

// Derives one global setting from another at startup.
void init_DEG_75_BSHavokPCH()
{
    DEG_75_BSHavokPCH = DEG_1_BSHavokPCH * 75.0f;
}

// @f4 0x142af9180  bscore/bscoremath.h:52
extern float DEG_1_BSHavokPCH;
extern const float real_42b40000;
extern float DEG_90_BSHavokPCH;

// src: reasoned name; dynamic initializer computing a scaled global from another global.
void InitScaledGlobal()
{
    DEG_90_BSHavokPCH = real_42b40000 * DEG_1_BSHavokPCH;
}

// @f4 0x142af91f0  bshavok/bhkconvert.h:58
extern float fHk2BSScaleSC_BSHavokPCH;
extern float fBS2HkScaleSC_BSHavokPCH;

// Derives one global setting from another at startup.
void init_bhkConvert_fBS2HkScaleSC_BSHavokPCH()
{
    fBS2HkScaleSC_BSHavokPCH = 1.0f / fHk2BSScaleSC_BSHavokPCH;
}

// @f4 0x142af9210  bshavok/bhkconvert.h:61
extern float fBS2HkScaleSC_BSHavokPCH;
extern float vBS2HkScaleSC_BSHavokPCH;
extern float vBS2HkScaleSC_m128_f32_1_BSHavokPCH;
extern float vBS2HkScaleSC_m128_f32_2_BSHavokPCH;

void init_bhkConvert_vBS2HkScaleSC_BSHavokPCH()
{
	vBS2HkScaleSC_BSHavokPCH = fBS2HkScaleSC_BSHavokPCH;
	vBS2HkScaleSC_m128_f32_1_BSHavokPCH = fBS2HkScaleSC_BSHavokPCH;
	vBS2HkScaleSC_m128_f32_2_BSHavokPCH = fBS2HkScaleSC_BSHavokPCH;
}

// @f4 0x142af9240  bshavok/bhkconvert.h:55
extern float fHk2BSScaleSC_BSHavokPCH;
extern float vHk2BSScaleSC_BSHavokPCH;
extern float vHk2BSScaleSC_m128_f32_1_BSHavokPCH;
extern float vHk2BSScaleSC_m128_f32_2_BSHavokPCH;

void init_bhkConvert_vHk2BSScaleSC_BSHavokPCH()
{
	vHk2BSScaleSC_BSHavokPCH = fHk2BSScaleSC_BSHavokPCH;
	vHk2BSScaleSC_m128_f32_1_BSHavokPCH = fHk2BSScaleSC_BSHavokPCH;
	vHk2BSScaleSC_m128_f32_2_BSHavokPCH = fHk2BSScaleSC_BSHavokPCH;
}

// @f4 0x142c008c0
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char std_error_category_vftable;
extern void* std_Error_objects_int_Generic_object;

void atexit_std_Error_objects_int_Generic_object_BSHavokPCH()
{
    std_Error_objects_int_Generic_object = &std_error_category_vftable;
}

// @f4 0x142c008d0
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char std_error_category_vftable;
extern void* std_Error_objects_int_Iostream_object;

void atexit_std_Error_objects_int_Iostream_object_BSHavokPCH()
{
    std_Error_objects_int_Iostream_object = &std_error_category_vftable;
}

// @f4 0x142c008e0
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char std_error_category_vftable;
extern void* std_Error_objects_int_System_object;

void atexit_std_Error_objects_int_System_object_BSHavokPCH()
{
    std_Error_objects_int_System_object = &std_error_category_vftable;
}
