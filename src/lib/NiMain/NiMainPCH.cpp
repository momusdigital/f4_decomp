// Functions of lib/NiMain/NiMainPCH in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stdint.h>
#include <xmmintrin.h>
#include <intrin.h>
#include "BSTArray.h"
#include "Setting.h"

// @f4 0x142aef6f0  VC/xmemory0:627
void atexit_std_Error_objects_int_Generic_object_NiMainPCH();
int atexit_atonexit(void (*fn)());

// src: RTTI (the destroyed object std_Error_objects_int_Generic_object is statically initialised with the std::_Generic_error_category vtable)
// Registers the exit-time destructor of that std::_Generic_error_category object (this unit's copy of the registration).
int RegisterExitDestructor_std_Generic_error_category()
{
    return atexit_atonexit(atexit_std_Error_objects_int_Generic_object_NiMainPCH);
}

// @f4 0x142aef700  VC/xmemory0:627
void atexit_std_Error_objects_int_Iostream_object_NiMainPCH();
int atexit_atonexit(void (*fn)());

// src: RTTI (the destroyed object std_Error_objects_int_Iostream_object is statically initialised with the std::_Iostream_error_category vtable)
// Registers the exit-time destructor of that std::_Iostream_error_category object (this unit's copy of the registration).
int RegisterExitDestructor_std_Iostream_error_category()
{
    return atexit_atonexit(atexit_std_Error_objects_int_Iostream_object_NiMainPCH);
}

// @f4 0x142aef710  VC/xmemory0:627
void atexit_std_Error_objects_int_System_object_NiMainPCH();
int atexit_atonexit(void (*fn)());

// src: RTTI (the destroyed object std_Error_objects_int_System_object is statically initialised with the std::_System_error_category vtable)
// Registers the exit-time destructor of that std::_System_error_category object (this unit's copy of the registration).
int RegisterExitDestructor_std_System_error_category()
{
    return atexit_atonexit(atexit_std_Error_objects_int_System_object_NiMainPCH);
}

// @f4 0x142aef740  bscore/bscoremath.h:46
extern float DEG_1_NiMainPCH;
extern float DEG_10_NiMainPCH;

// Derives one global setting from another at startup.
void init_DEG_10_NiMainPCH()
{
    DEG_10_NiMainPCH = DEG_1_NiMainPCH * 10.0f;
}

// @f4 0x142aef760  bscore/bscoremath.h:53
extern float DEG_1_NiMainPCH;
extern float DEG_120_NiMainPCH;

// Derives one global setting from another at startup.
void init_DEG_120_NiMainPCH()
{
    DEG_120_NiMainPCH = DEG_1_NiMainPCH * 120.0f;
}

// @f4 0x142aef780  bscore/bscoremath.h:54
extern float DEG_1_NiMainPCH;
extern float DEG_135_NiMainPCH;

// Derives one global setting from another at startup.
void init_DEG_135_NiMainPCH()
{
    DEG_135_NiMainPCH = DEG_1_NiMainPCH * 135.0f;
}

// @f4 0x142aef7a0  bscore/bscoremath.h:55
extern float DEG_1_NiMainPCH;
extern float DEG_150_NiMainPCH;

// Derives one global setting from another at startup.
void init_DEG_150_NiMainPCH()
{
    DEG_150_NiMainPCH = DEG_1_NiMainPCH * 150.0f;
}

// @f4 0x142aef7c0  bscore/bscoremath.h:47
extern float DEG_1_NiMainPCH;
extern float DEG_15_NiMainPCH;

// Derives one global setting from another at startup.
void init_DEG_15_NiMainPCH()
{
    DEG_15_NiMainPCH = DEG_1_NiMainPCH * 15.0f;
}

// @f4 0x142aef7e0  bscore/bscoremath.h:56
extern float DEG_1_NiMainPCH;
extern float DEG_180_NiMainPCH;

// Derives one global setting from another at startup.
void init_DEG_180_NiMainPCH()
{
    DEG_180_NiMainPCH = DEG_1_NiMainPCH * 180.0f;
}

// @f4 0x142aef800  bscore/bscoremath.h:44
extern float DEG_TO_RAD_NiMainPCH;
extern float DEG_1_NiMainPCH;

void init_DEG_1_NiMainPCH()
{
    DEG_1_NiMainPCH = DEG_TO_RAD_NiMainPCH;
}

// @f4 0x142aef820  bscore/bscoremath.h:57
extern float DEG_1_NiMainPCH;
extern float DEG_270_NiMainPCH;

// Derives one global setting from another at startup.
void init_DEG_270_NiMainPCH()
{
    DEG_270_NiMainPCH = DEG_1_NiMainPCH * 270.0f;
}

// @f4 0x142aef840  bscore/bscoremath.h:48
extern float DEG_1_NiMainPCH;
extern float DEG_30_NiMainPCH;

// Derives one global setting from another at startup.
void init_DEG_30_NiMainPCH()
{
    DEG_30_NiMainPCH = DEG_1_NiMainPCH * 30.0f;
}

// @f4 0x142aef860  bscore/bscoremath.h:58
extern float DEG_1_NiMainPCH;
extern float DEG_360_NiMainPCH;

// Derives one global setting from another at startup.
void init_DEG_360_NiMainPCH()
{
    DEG_360_NiMainPCH = DEG_1_NiMainPCH * 360.0f;
}

// @f4 0x142aef880  bscore/bscoremath.h:49
extern float DEG_1_NiMainPCH;
extern float DEG_45_NiMainPCH;

// Derives one global setting from another at startup.
void init_DEG_45_NiMainPCH()
{
    DEG_45_NiMainPCH = DEG_1_NiMainPCH * 45.0f;
}

// @f4 0x142aef8a0  bscore/bscoremath.h:45
extern float DEG_1_NiMainPCH;
extern float DEG_5_NiMainPCH;

// Derives one global setting from another at startup.
void init_DEG_5_NiMainPCH()
{
    DEG_5_NiMainPCH = DEG_1_NiMainPCH * 5.0f;
}

// @f4 0x142aef8c0  bscore/bscoremath.h:50
extern float DEG_1_NiMainPCH;
extern float DEG_60_NiMainPCH;

// Derives one global setting from another at startup.
void init_DEG_60_NiMainPCH()
{
    DEG_60_NiMainPCH = DEG_1_NiMainPCH * 60.0f;
}

// @f4 0x142aef8e0  bscore/bscoremath.h:51
extern float DEG_1_NiMainPCH;
extern float DEG_75_NiMainPCH;

// Derives one global setting from another at startup.
void init_DEG_75_NiMainPCH()
{
    DEG_75_NiMainPCH = DEG_1_NiMainPCH * 75.0f;
}

// @f4 0x142aef900  bscore/bscoremath.h:52
extern float DEG_1_NiMainPCH;
extern float DEG_90_NiMainPCH;

// Derives one global setting from another at startup.
void init_DEG_90_NiMainPCH()
{
    DEG_90_NiMainPCH = DEG_1_NiMainPCH * 90.0f;
}

// @f4 0x142bfe0a0
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char std_error_category_vftable;
extern void* std_Error_objects_int_Generic_object;

void atexit_std_Error_objects_int_Generic_object_NiMainPCH()
{
    std_Error_objects_int_Generic_object = &std_error_category_vftable;
}

// @f4 0x142bfe0b0
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char std_error_category_vftable;
extern void* std_Error_objects_int_Iostream_object;

void atexit_std_Error_objects_int_Iostream_object_NiMainPCH()
{
    std_Error_objects_int_Iostream_object = &std_error_category_vftable;
}

// @f4 0x142bfe0c0
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char std_error_category_vftable;
extern void* std_Error_objects_int_System_object;

void atexit_std_Error_objects_int_System_object_NiMainPCH()
{
    std_Error_objects_int_System_object = &std_error_category_vftable;
}
