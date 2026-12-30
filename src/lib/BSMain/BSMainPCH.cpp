// Functions of lib/BSMain/BSMainPCH in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <string.h>
#include "Setting.h"
#include <stdlib.h>
#include <intrin.h>
#include "BSTArray.h"

// @f4 0x142af5550  VC/xmemory0:627
void atexit_std_Error_objects_int_Generic_object_BSMainPCH();
int atexit_atonexit(void (*fn)());

// src: RTTI (the destroyed object std_Error_objects_int_Generic_object is statically initialised with the std::_Generic_error_category vtable)
// Registers the exit-time destructor of that std::_Generic_error_category object (this unit's copy of the registration).
int RegisterExitDestructor_std_Generic_error_category()
{
    return atexit_atonexit(atexit_std_Error_objects_int_Generic_object_BSMainPCH);
}

// @f4 0x142af5560  VC/xmemory0:627
void atexit_std_Error_objects_int_Iostream_object_BSMainPCH();
int atexit_atonexit(void (*fn)());

// src: RTTI (the destroyed object std_Error_objects_int_Iostream_object is statically initialised with the std::_Iostream_error_category vtable)
// Registers the exit-time destructor of that std::_Iostream_error_category object (this unit's copy of the registration).
int RegisterExitDestructor_std_Iostream_error_category()
{
    return atexit_atonexit(atexit_std_Error_objects_int_Iostream_object_BSMainPCH);
}

// @f4 0x142af5570  VC/xmemory0:627
void atexit_std_Error_objects_int_System_object_BSMainPCH();
int atexit_atonexit(void (*fn)());

// src: RTTI (the destroyed object std_Error_objects_int_System_object is statically initialised with the std::_System_error_category vtable)
// Registers the exit-time destructor of that std::_System_error_category object (this unit's copy of the registration).
int RegisterExitDestructor_std_System_error_category()
{
    return atexit_atonexit(atexit_std_Error_objects_int_System_object_BSMainPCH);
}

// @f4 0x142af55a0  bscore/bscoremath.h:46
extern float DEG_10_BSMainPCH;
extern float DEG_1_BSMainPCH;

void init_DEG_10_BSMainPCH()
{
    DEG_10_BSMainPCH = DEG_1_BSMainPCH * 1e+01f;
}

// @f4 0x142af55c0  bscore/bscoremath.h:53
extern float DEG_120_BSMainPCH;
extern float DEG_1_BSMainPCH;

void init_DEG_120_BSMainPCH()
{
    DEG_120_BSMainPCH = DEG_1_BSMainPCH * 1.2e+02f;
}

// @f4 0x142af55e0  bscore/bscoremath.h:54
extern float DEG_135_BSMainPCH;
extern float DEG_1_BSMainPCH;

void init_DEG_135_BSMainPCH()
{
    DEG_135_BSMainPCH = DEG_1_BSMainPCH * 135.0f;
}

// @f4 0x142af5600  bscore/bscoremath.h:55
extern float DEG_150_BSMainPCH;
extern float DEG_1_BSMainPCH;

void init_DEG_150_BSMainPCH()
{
    DEG_150_BSMainPCH = DEG_1_BSMainPCH * 1.5e+02f;
}

// @f4 0x142af5620  bscore/bscoremath.h:47
extern float DEG_15_BSMainPCH;
extern float DEG_1_BSMainPCH;

void init_DEG_15_BSMainPCH()
{
    DEG_15_BSMainPCH = DEG_1_BSMainPCH * 15.0f;
}

// @f4 0x142af5640  bscore/bscoremath.h:56
extern float DEG_180_BSMainPCH;
extern float DEG_1_BSMainPCH;

void init_DEG_180_BSMainPCH()
{
    DEG_180_BSMainPCH = DEG_1_BSMainPCH * 1.8e+02f;
}

// @f4 0x142af5660  bscore/bscoremath.h:44
extern float DEG_TO_RAD_BSMainPCH;
extern float DEG_1_BSMainPCH;

void init_DEG_1_BSMainPCH()
{
    DEG_1_BSMainPCH = DEG_TO_RAD_BSMainPCH;
}

// @f4 0x142af5680  bscore/bscoremath.h:57
extern float DEG_270_BSMainPCH;
extern float DEG_1_BSMainPCH;

void init_DEG_270_BSMainPCH()
{
    DEG_270_BSMainPCH = DEG_1_BSMainPCH * 2.7e+02f;
}

// @f4 0x142af56a0  bscore/bscoremath.h:48
extern float DEG_30_BSMainPCH;
extern float DEG_1_BSMainPCH;

void init_DEG_30_BSMainPCH()
{
    DEG_30_BSMainPCH = DEG_1_BSMainPCH * 3e+01f;
}

// @f4 0x142af56c0  bscore/bscoremath.h:58
extern float DEG_360_BSMainPCH;
extern float DEG_1_BSMainPCH;

void init_DEG_360_BSMainPCH()
{
    DEG_360_BSMainPCH = DEG_1_BSMainPCH * 3.6e+02f;
}

// @f4 0x142af56e0  bscore/bscoremath.h:49
extern float DEG_45_BSMainPCH;
extern float DEG_1_BSMainPCH;

void init_DEG_45_BSMainPCH()
{
    DEG_45_BSMainPCH = DEG_1_BSMainPCH * 45.0f;
}

// @f4 0x142af5700  bscore/bscoremath.h:45
extern float DEG_5_BSMainPCH;
extern float DEG_1_BSMainPCH;

void init_DEG_5_BSMainPCH()
{
    DEG_5_BSMainPCH = DEG_1_BSMainPCH * 5.0f;
}

// @f4 0x142af5720  bscore/bscoremath.h:50
extern float DEG_60_BSMainPCH;
extern float DEG_1_BSMainPCH;

void init_DEG_60_BSMainPCH()
{
    DEG_60_BSMainPCH = DEG_1_BSMainPCH * 6e+01f;
}

// @f4 0x142af5740  bscore/bscoremath.h:51
extern float DEG_75_BSMainPCH;
extern float DEG_1_BSMainPCH;

void init_DEG_75_BSMainPCH()
{
    DEG_75_BSMainPCH = DEG_1_BSMainPCH * 75.0f;
}

// @f4 0x142af5760  bscore/bscoremath.h:52
extern float DEG_90_BSMainPCH;
extern float DEG_1_BSMainPCH;

void init_DEG_90_BSMainPCH()
{
    DEG_90_BSMainPCH = DEG_1_BSMainPCH * 9e+01f;
}

// @f4 0x142bfebf0
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char std_error_category_vftable;
extern void* std_Error_objects_int_Generic_object;

void atexit_std_Error_objects_int_Generic_object_BSMainPCH()
{
    std_Error_objects_int_Generic_object = &std_error_category_vftable;
}

// @f4 0x142bfec00
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char std_error_category_vftable;
extern void* std_Error_objects_int_Iostream_object;

void atexit_std_Error_objects_int_Iostream_object_BSMainPCH()
{
    std_Error_objects_int_Iostream_object = &std_error_category_vftable;
}

// @f4 0x142bfec10
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char std_error_category_vftable;
extern void* std_Error_objects_int_System_object;

void atexit_std_Error_objects_int_System_object_BSMainPCH()
{
    std_Error_objects_int_System_object = &std_error_category_vftable;
}
