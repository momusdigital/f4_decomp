// Functions of lib/BSSystem/BSSystemPCH in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <windows.h>
#include <new>
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <intrin.h>
#include <stdint.h>

// @f4 0x142aee380  VC/xmemory0:627
void atexit_std_Error_objects_int_Generic_object_BSSystemPCH();
int atexit_atonexit(void (*fn)());

// src: RTTI (the destroyed object std_Error_objects_int_Generic_object is statically initialised with the std::_Generic_error_category vtable)
// Registers the exit-time destructor of that std::_Generic_error_category object (this unit's copy of the registration).
int RegisterExitDestructor_std_Generic_error_category()
{
    return atexit_atonexit(atexit_std_Error_objects_int_Generic_object_BSSystemPCH);
}

// @f4 0x142aee390  VC/xmemory0:627
void atexit_std_Error_objects_int_Iostream_object_BSSystemPCH();
int atexit_atonexit(void (*fn)());

// src: RTTI (the destroyed object std_Error_objects_int_Iostream_object is statically initialised with the std::_Iostream_error_category vtable)
// Registers the exit-time destructor of that std::_Iostream_error_category object (this unit's copy of the registration).
int RegisterExitDestructor_std_Iostream_error_category()
{
    return atexit_atonexit(atexit_std_Error_objects_int_Iostream_object_BSSystemPCH);
}

// @f4 0x142aee3a0  VC/xmemory0:627
void atexit_std_Error_objects_int_System_object_BSSystemPCH();
int atexit_atonexit(void (*fn)());

// src: RTTI (the destroyed object std_Error_objects_int_System_object is statically initialised with the std::_System_error_category vtable)
// Registers the exit-time destructor of that std::_System_error_category object (this unit's copy of the registration).
int RegisterExitDestructor_std_System_error_category()
{
    return atexit_atonexit(atexit_std_Error_objects_int_System_object_BSSystemPCH);
}

// @f4 0x142aee3d0  bscore/bscoremath.h:46
extern float DEG_1_BSSystemPCH;
extern float DEG_10_BSSystemPCH;

// Derives one global setting from another at startup.
void init_DEG_10_BSSystemPCH()
{
    DEG_10_BSSystemPCH = DEG_1_BSSystemPCH * 10.0f;
}

// @f4 0x142aee3f0  bscore/bscoremath.h:53
extern float DEG_1_BSSystemPCH;
extern float DEG_120_BSSystemPCH;

// Derives one global setting from another at startup.
void init_DEG_120_BSSystemPCH()
{
    DEG_120_BSSystemPCH = DEG_1_BSSystemPCH * 120.0f;
}

// @f4 0x142aee410  bscore/bscoremath.h:54
extern float DEG_1_BSSystemPCH;
extern float DEG_135_BSSystemPCH;

// Derives one global setting from another at startup.
void init_DEG_135_BSSystemPCH()
{
    DEG_135_BSSystemPCH = DEG_1_BSSystemPCH * 135.0f;
}

// @f4 0x142aee430  bscore/bscoremath.h:55
extern float DEG_1_BSSystemPCH;
extern float DEG_150_BSSystemPCH;

// Derives one global setting from another at startup.
void init_DEG_150_BSSystemPCH()
{
    DEG_150_BSSystemPCH = DEG_1_BSSystemPCH * 150.0f;
}

// @f4 0x142aee450  bscore/bscoremath.h:47
extern float DEG_1_BSSystemPCH;
extern float DEG_15_BSSystemPCH;

// Derives one global setting from another at startup.
void init_DEG_15_BSSystemPCH()
{
    DEG_15_BSSystemPCH = DEG_1_BSSystemPCH * 15.0f;
}

// @f4 0x142aee470  bscore/bscoremath.h:56
extern float DEG_1_BSSystemPCH;
extern float DEG_180_BSSystemPCH;

// Derives one global setting from another at startup.
void init_DEG_180_BSSystemPCH()
{
    DEG_180_BSSystemPCH = DEG_1_BSSystemPCH * 180.0f;
}

// @f4 0x142aee490  bscore/bscoremath.h:44
extern float DEG_TO_RAD_BSSystemPCH;
extern float DEG_1_BSSystemPCH;

void init_DEG_1_BSSystemPCH()
{
    DEG_1_BSSystemPCH = DEG_TO_RAD_BSSystemPCH;
}

// @f4 0x142aee4b0  bscore/bscoremath.h:57
extern float DEG_1_BSSystemPCH;
extern float DEG_270_BSSystemPCH;

// Derives one global setting from another at startup.
void init_DEG_270_BSSystemPCH()
{
    DEG_270_BSSystemPCH = DEG_1_BSSystemPCH * 270.0f;
}

// @f4 0x142aee4d0  bscore/bscoremath.h:48
extern float DEG_1_BSSystemPCH;
extern float DEG_30_BSSystemPCH;

// Derives one global setting from another at startup.
void init_DEG_30_BSSystemPCH()
{
    DEG_30_BSSystemPCH = DEG_1_BSSystemPCH * 30.0f;
}

// @f4 0x142aee4f0  bscore/bscoremath.h:58
extern float DEG_1_BSSystemPCH;
extern float DEG_360_BSSystemPCH;

// Derives one global setting from another at startup.
void init_DEG_360_BSSystemPCH()
{
    DEG_360_BSSystemPCH = DEG_1_BSSystemPCH * 360.0f;
}

// @f4 0x142aee510  bscore/bscoremath.h:49
extern float DEG_1_BSSystemPCH;
extern float DEG_45_BSSystemPCH;

// Derives one global setting from another at startup.
void init_DEG_45_BSSystemPCH()
{
    DEG_45_BSSystemPCH = DEG_1_BSSystemPCH * 45.0f;
}

// @f4 0x142aee530  bscore/bscoremath.h:45
extern float DEG_1_BSSystemPCH;
extern float DEG_5_BSSystemPCH;

// Derives one global setting from another at startup.
void init_DEG_5_BSSystemPCH()
{
    DEG_5_BSSystemPCH = DEG_1_BSSystemPCH * 5.0f;
}

// @f4 0x142aee550  bscore/bscoremath.h:50
extern float DEG_1_BSSystemPCH;
extern float DEG_60_BSSystemPCH;

// Derives one global setting from another at startup.
void init_DEG_60_BSSystemPCH()
{
    DEG_60_BSSystemPCH = DEG_1_BSSystemPCH * 60.0f;
}

// @f4 0x142aee570  bscore/bscoremath.h:51
extern float DEG_1_BSSystemPCH;
extern float DEG_75_BSSystemPCH;

// Derives one global setting from another at startup.
void init_DEG_75_BSSystemPCH()
{
    DEG_75_BSSystemPCH = DEG_1_BSSystemPCH * 75.0f;
}

// @f4 0x142aee590  bscore/bscoremath.h:52
extern float DEG_1_BSSystemPCH;
extern float DEG_90_BSSystemPCH;

// Derives one global setting from another at startup.
void init_DEG_90_BSSystemPCH()
{
    DEG_90_BSSystemPCH = DEG_1_BSSystemPCH * 90.0f;
}

// @f4 0x142bfdf00
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char std_error_category_vftable;
extern void* std_Error_objects_int_Generic_object;

void atexit_std_Error_objects_int_Generic_object_BSSystemPCH()
{
    std_Error_objects_int_Generic_object = &std_error_category_vftable;
}

// @f4 0x142bfdf10
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char std_error_category_vftable;
extern void* std_Error_objects_int_Iostream_object;

void atexit_std_Error_objects_int_Iostream_object_BSSystemPCH()
{
    std_Error_objects_int_Iostream_object = &std_error_category_vftable;
}

// @f4 0x142bfdf20
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char std_error_category_vftable;
extern void* std_Error_objects_int_System_object;

void atexit_std_Error_objects_int_System_object_BSSystemPCH()
{
    std_Error_objects_int_System_object = &std_error_category_vftable;
}
