// Functions of lib/BSCore/BSCorePCH in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stdint.h>
#include <xmmintrin.h>
#include <string.h>
#include <windows.h>
#include <intrin.h>
#include "BSTArray.h"

// @f4 0x142aece30  VC/xmemory0:627
void atexit_std_Error_objects_int_Generic_object_BSCorePCH();
int atexit_atonexit(void (*fn)());

// src: RTTI (the destroyed object std_Error_objects_int_Generic_object is statically initialised with the std::_Generic_error_category vtable)
// Registers the exit-time destructor of that std::_Generic_error_category object (this unit's copy of the registration).
int RegisterExitDestructor_std_Generic_error_category()
{
    return atexit_atonexit(atexit_std_Error_objects_int_Generic_object_BSCorePCH);
}

// @f4 0x142aece40  VC/xmemory0:627
void atexit_std_Error_objects_int_Iostream_object_BSCorePCH();
int atexit_atonexit(void (*fn)());

// src: RTTI (the destroyed object std_Error_objects_int_Iostream_object is statically initialised with the std::_Iostream_error_category vtable)
// Registers the exit-time destructor of that std::_Iostream_error_category object (this unit's copy of the registration).
int RegisterExitDestructor_std_Iostream_error_category()
{
    return atexit_atonexit(atexit_std_Error_objects_int_Iostream_object_BSCorePCH);
}

// @f4 0x142aece50  VC/xmemory0:627
void atexit_std_Error_objects_int_System_object_BSCorePCH();
int atexit_atonexit(void (*fn)());

// src: RTTI (the destroyed object std_Error_objects_int_System_object is statically initialised with the std::_System_error_category vtable)
// Registers the exit-time destructor of that std::_System_error_category object (this unit's copy of the registration).
int RegisterExitDestructor_std_System_error_category()
{
    return atexit_atonexit(atexit_std_Error_objects_int_System_object_BSCorePCH);
}

// @f4 0x142aece80  bscore/bscoremath.h:46
extern float DEG_1_BSCorePCH;
extern float DEG_10_BSCorePCH;

// Derives one global setting from another at startup.
void init_DEG_10_BSCorePCH()
{
    DEG_10_BSCorePCH = DEG_1_BSCorePCH * 10.0f;
}

// @f4 0x142aecea0  bscore/bscoremath.h:53
extern float DEG_1_BSCorePCH;
extern float DEG_120_BSCorePCH;

// Derives one global setting from another at startup.
void init_DEG_120_BSCorePCH()
{
    DEG_120_BSCorePCH = DEG_1_BSCorePCH * 120.0f;
}

// @f4 0x142aecec0  bscore/bscoremath.h:54
extern float DEG_1_BSCorePCH;
extern float DEG_135_BSCorePCH;

// Derives one global setting from another at startup.
void init_DEG_135_BSCorePCH()
{
    DEG_135_BSCorePCH = DEG_1_BSCorePCH * 135.0f;
}

// @f4 0x142aecee0  bscore/bscoremath.h:55
extern float DEG_1_BSCorePCH;
extern float DEG_150_BSCorePCH;

// Derives one global setting from another at startup.
void init_DEG_150_BSCorePCH()
{
    DEG_150_BSCorePCH = DEG_1_BSCorePCH * 150.0f;
}

// @f4 0x142aecf00  bscore/bscoremath.h:47
extern float DEG_1_BSCorePCH;
extern float DEG_15_BSCorePCH;

// Derives one global setting from another at startup.
void init_DEG_15_BSCorePCH()
{
    DEG_15_BSCorePCH = DEG_1_BSCorePCH * 15.0f;
}

// @f4 0x142aecf20  bscore/bscoremath.h:56
extern float DEG_1_BSCorePCH;
extern float DEG_180_BSCorePCH;

// Derives one global setting from another at startup.
void init_DEG_180_BSCorePCH()
{
    DEG_180_BSCorePCH = DEG_1_BSCorePCH * 180.0f;
}

// @f4 0x142aecf40  bscore/bscoremath.h:44
extern float DEG_TO_RAD_BSCorePCH;
extern float DEG_1_BSCorePCH;

void init_DEG_1_BSCorePCH()
{
    DEG_1_BSCorePCH = DEG_TO_RAD_BSCorePCH;
}

// @f4 0x142aecf60  bscore/bscoremath.h:57
extern float DEG_1_BSCorePCH;
extern float DEG_270_BSCorePCH;

// Derives one global setting from another at startup.
void init_DEG_270_BSCorePCH()
{
    DEG_270_BSCorePCH = DEG_1_BSCorePCH * 270.0f;
}

// @f4 0x142aecf80  bscore/bscoremath.h:48
extern float DEG_1_BSCorePCH;
extern float DEG_30_BSCorePCH;

// Derives one global setting from another at startup.
void init_DEG_30_BSCorePCH()
{
    DEG_30_BSCorePCH = DEG_1_BSCorePCH * 30.0f;
}

// @f4 0x142aecfa0  bscore/bscoremath.h:58
extern float DEG_1_BSCorePCH;
extern float DEG_360_BSCorePCH;

// Derives one global setting from another at startup.
void init_DEG_360_BSCorePCH()
{
    DEG_360_BSCorePCH = DEG_1_BSCorePCH * 360.0f;
}

// @f4 0x142aecfc0  bscore/bscoremath.h:49
extern float DEG_1_BSCorePCH;
extern float DEG_45_BSCorePCH;

// Derives one global setting from another at startup.
void init_DEG_45_BSCorePCH()
{
    DEG_45_BSCorePCH = DEG_1_BSCorePCH * 45.0f;
}

// @f4 0x142aecfe0  bscore/bscoremath.h:45
extern float DEG_1_BSCorePCH;
extern float DEG_5_BSCorePCH;

// Derives one global setting from another at startup.
void init_DEG_5_BSCorePCH()
{
    DEG_5_BSCorePCH = DEG_1_BSCorePCH * 5.0f;
}

// @f4 0x142aed000  bscore/bscoremath.h:50
extern float DEG_1_BSCorePCH;
extern float DEG_60_BSCorePCH;

// Derives one global setting from another at startup.
void init_DEG_60_BSCorePCH()
{
    DEG_60_BSCorePCH = DEG_1_BSCorePCH * 60.0f;
}

// @f4 0x142aed020  bscore/bscoremath.h:51
extern float DEG_1_BSCorePCH;
extern float DEG_75_BSCorePCH;

// Derives one global setting from another at startup.
void init_DEG_75_BSCorePCH()
{
    DEG_75_BSCorePCH = DEG_1_BSCorePCH * 75.0f;
}

// @f4 0x142aed040  bscore/bscoremath.h:52
extern float DEG_1_BSCorePCH;
extern float DEG_90_BSCorePCH;

// Derives one global setting from another at startup.
void init_DEG_90_BSCorePCH()
{
    DEG_90_BSCorePCH = DEG_1_BSCorePCH * 90.0f;
}

// @f4 0x142bfd3e0
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char std_error_category_vftable;
extern void* std_Error_objects_int_Generic_object;

void atexit_std_Error_objects_int_Generic_object_BSCorePCH()
{
    std_Error_objects_int_Generic_object = &std_error_category_vftable;
}

// @f4 0x142bfd3f0
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char std_error_category_vftable;
extern void* std_Error_objects_int_Iostream_object;

void atexit_std_Error_objects_int_Iostream_object_BSCorePCH()
{
    std_Error_objects_int_Iostream_object = &std_error_category_vftable;
}

// @f4 0x142bfd400
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char std_error_category_vftable;
extern void* std_Error_objects_int_System_object;

void atexit_std_Error_objects_int_System_object_BSCorePCH()
{
    std_Error_objects_int_System_object = &std_error_category_vftable;
}
