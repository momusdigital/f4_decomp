// Functions of lib/NiAnimation/NiAnimationPCH in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include "BSTArray.h"
#include "Setting.h"

// @f4 0x142af0d30  VC/xmemory0:627
void atexit_std_Error_objects_int_Generic_object_NiAnimationPCH();
int atexit_atonexit(void (*fn)());

// src: RTTI (the destroyed object std_Error_objects_int_Generic_object is statically initialised with the std::_Generic_error_category vtable)
// Registers the exit-time destructor of that std::_Generic_error_category object (this unit's copy of the registration).
int RegisterExitDestructor_std_Generic_error_category()
{
    return atexit_atonexit(atexit_std_Error_objects_int_Generic_object_NiAnimationPCH);
}

// @f4 0x142af0d40  VC/xmemory0:627
void atexit_std_Error_objects_int_Iostream_object_NiAnimationPCH();
int atexit_atonexit(void (*fn)());

// src: RTTI (the destroyed object std_Error_objects_int_Iostream_object is statically initialised with the std::_Iostream_error_category vtable)
// Registers the exit-time destructor of that std::_Iostream_error_category object (this unit's copy of the registration).
int RegisterExitDestructor_std_Iostream_error_category()
{
    return atexit_atonexit(atexit_std_Error_objects_int_Iostream_object_NiAnimationPCH);
}

// @f4 0x142af0d50  VC/xmemory0:627
void atexit_std_Error_objects_int_System_object_NiAnimationPCH();
int atexit_atonexit(void (*fn)());

// src: RTTI (the destroyed object std_Error_objects_int_System_object is statically initialised with the std::_System_error_category vtable)
// Registers the exit-time destructor of that std::_System_error_category object (this unit's copy of the registration).
int RegisterExitDestructor_std_System_error_category()
{
    return atexit_atonexit(atexit_std_Error_objects_int_System_object_NiAnimationPCH);
}

// @f4 0x142af0d80  bscore/bscoremath.h:46
extern float DEG_1_NiAnimationPCH;
extern float DEG_10_NiAnimationPCH;

// Derives one global setting from another at startup.
void init_DEG_10_NiAnimationPCH()
{
    DEG_10_NiAnimationPCH = DEG_1_NiAnimationPCH * 10.0f;
}

// @f4 0x142af0da0  bscore/bscoremath.h:53
extern float DEG_1_NiAnimationPCH;
extern float DEG_120_NiAnimationPCH;

// Derives one global setting from another at startup.
void init_DEG_120_NiAnimationPCH()
{
    DEG_120_NiAnimationPCH = DEG_1_NiAnimationPCH * 120.0f;
}

// @f4 0x142af0dc0  bscore/bscoremath.h:54
extern float DEG_1_NiAnimationPCH;
extern float DEG_135_NiAnimationPCH;

// Derives one global setting from another at startup.
void init_DEG_135_NiAnimationPCH()
{
    DEG_135_NiAnimationPCH = DEG_1_NiAnimationPCH * 135.0f;
}

// @f4 0x142af0de0  bscore/bscoremath.h:55
extern float DEG_1_NiAnimationPCH;
extern float DEG_150_NiAnimationPCH;

// Derives one global setting from another at startup.
void init_DEG_150_NiAnimationPCH()
{
    DEG_150_NiAnimationPCH = DEG_1_NiAnimationPCH * 150.0f;
}

// @f4 0x142af0e00  bscore/bscoremath.h:47
extern float DEG_1_NiAnimationPCH;
extern float DEG_15_NiAnimationPCH;

// Derives one global setting from another at startup.
void init_DEG_15_NiAnimationPCH()
{
    DEG_15_NiAnimationPCH = DEG_1_NiAnimationPCH * 15.0f;
}

// @f4 0x142af0e20  bscore/bscoremath.h:56
extern float DEG_1_NiAnimationPCH;
extern float real_43340000;
extern float DEG_180_NiAnimationPCH;
// Scales the global value by the factor and stores the result.
void init_DEG_180_NiAnimationPCH()
{
    DEG_180_NiAnimationPCH = real_43340000 * DEG_1_NiAnimationPCH;
}

// @f4 0x142af0e40  bscore/bscoremath.h:44
extern float DEG_TO_RAD_NiAnimationPCH;
extern float DEG_1_NiAnimationPCH;

void init_DEG_1_NiAnimationPCH()
{
    DEG_1_NiAnimationPCH = DEG_TO_RAD_NiAnimationPCH;
}

// @f4 0x142af0e60  bscore/bscoremath.h:57
extern float DEG_1_NiAnimationPCH;
extern float DEG_270_NiAnimationPCH;

// Derives one global setting from another at startup.
void init_DEG_270_NiAnimationPCH()
{
    DEG_270_NiAnimationPCH = DEG_1_NiAnimationPCH * 270.0f;
}

// @f4 0x142af0e80  bscore/bscoremath.h:48
extern float DEG_1_NiAnimationPCH;
extern float DEG_30_NiAnimationPCH;

// Derives one global setting from another at startup.
void init_DEG_30_NiAnimationPCH()
{
    DEG_30_NiAnimationPCH = DEG_1_NiAnimationPCH * 30.0f;
}

// @f4 0x142af0ea0  bscore/bscoremath.h:58
extern float DEG_1_NiAnimationPCH;
extern float DEG_360_NiAnimationPCH;

// Derives one global setting from another at startup.
void init_DEG_360_NiAnimationPCH()
{
    DEG_360_NiAnimationPCH = DEG_1_NiAnimationPCH * 360.0f;
}

// @f4 0x142af0ec0  bscore/bscoremath.h:49
extern float DEG_1_NiAnimationPCH;
extern float DEG_45_NiAnimationPCH;

// Derives one global setting from another at startup.
void init_DEG_45_NiAnimationPCH()
{
    DEG_45_NiAnimationPCH = DEG_1_NiAnimationPCH * 45.0f;
}

// @f4 0x142af0ee0  bscore/bscoremath.h:45
extern float DEG_1_NiAnimationPCH;
extern float DEG_5_NiAnimationPCH;

// Derives one global setting from another at startup.
void init_DEG_5_NiAnimationPCH()
{
    DEG_5_NiAnimationPCH = DEG_1_NiAnimationPCH * 5.0f;
}

// @f4 0x142af0f00  bscore/bscoremath.h:50
extern float DEG_1_NiAnimationPCH;
extern float DEG_60_NiAnimationPCH;

// Derives one global setting from another at startup.
void init_DEG_60_NiAnimationPCH()
{
    DEG_60_NiAnimationPCH = DEG_1_NiAnimationPCH * 60.0f;
}

// @f4 0x142af0f20  bscore/bscoremath.h:51
extern float DEG_1_NiAnimationPCH;
extern float DEG_75_NiAnimationPCH;

// Derives one global setting from another at startup.
void init_DEG_75_NiAnimationPCH()
{
    DEG_75_NiAnimationPCH = DEG_1_NiAnimationPCH * 75.0f;
}

// @f4 0x142af0f40  bscore/bscoremath.h:52
extern float DEG_1_NiAnimationPCH;
extern float DEG_90_NiAnimationPCH;

// Derives one global setting from another at startup.
void init_DEG_90_NiAnimationPCH()
{
    DEG_90_NiAnimationPCH = DEG_1_NiAnimationPCH * 90.0f;
}

// @f4 0x142bfe1f0
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char std_error_category_vftable;
extern void* std_Error_objects_int_Generic_object;

void atexit_std_Error_objects_int_Generic_object_NiAnimationPCH()
{
    std_Error_objects_int_Generic_object = &std_error_category_vftable;
}

// @f4 0x142bfe200
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char std_error_category_vftable;
extern void* std_Error_objects_int_Iostream_object;

void atexit_std_Error_objects_int_Iostream_object_NiAnimationPCH()
{
    std_Error_objects_int_Iostream_object = &std_error_category_vftable;
}

// @f4 0x142bfe210
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char std_error_category_vftable;
extern void* std_Error_objects_int_System_object;

void atexit_std_Error_objects_int_System_object_NiAnimationPCH()
{
    std_Error_objects_int_System_object = &std_error_category_vftable;
}
